#include <gtest/gtest.h>

#include "Game.hpp"
#include "constants.hpp"
#include "types.hpp"

using namespace backend;

TEST(GameTest, RejectsInvalidActionsInWrongStates) {
    Game game;

    EXPECT_EQ(game.do_bet(MIN_BET).error_, GameError::WrongState);
    EXPECT_EQ(game.hit().error_, GameError::WrongState);
    EXPECT_EQ(game.stand().error_, GameError::WrongState);
    EXPECT_EQ(game.next_round().error_, GameError::WrongState);

    EXPECT_EQ(game.start(0).error_, GameError::NoPlayers);
}

TEST(GameTest, ValidatesBetAmounts) {
    Game game;
    game.start(1);

    EXPECT_EQ(game.do_bet(MIN_BET - 1).error_, GameError::BetOutOfRange);
    EXPECT_EQ(game.do_bet(START_BALANCE + 100).error_, GameError::NotEnoughMoney);
    EXPECT_EQ(game.hit().error_, GameError::WrongState);
}

TEST(GameTest, BettingAndDealingFlowForTwoPlayers) {
    Game game;
    auto data = game.start(2);
    ASSERT_EQ(data.error_, GameError::None);
    EXPECT_EQ(data.state_, States::Betting);
    EXPECT_EQ(data.players_.size(), std::size_t{2});
    EXPECT_EQ(data.current_player_, std::size_t{0});

    data = game.do_bet(100);
    ASSERT_EQ(data.error_, GameError::None);
    EXPECT_EQ(data.state_, States::Betting);
    EXPECT_EQ(data.current_player_, std::size_t{1});
    EXPECT_EQ(data.players_[0].bet_, 100);
    EXPECT_EQ(data.players_[0].balance_, START_BALANCE - 100);

    data = game.do_bet(200);
    ASSERT_EQ(data.error_, GameError::None);

    ASSERT_GE(data.dealer_.hand_.cards_.size(), std::size_t{2});
    EXPECT_FALSE(data.dealer_.hand_.cards_[0].is_face_down_);

    EXPECT_EQ(data.players_[0].hand_.cards_.size(), std::size_t{2});
    EXPECT_EQ(data.players_[1].hand_.cards_.size(), std::size_t{2});

    // Блэкджек выпадает случайно. Такой игрок сразу завершает ход,
    // поэтому текущим становится следующий игрок без блэкджека.
    const bool first_blackjack = data.players_[0].hand_.is_blackjack_;
    const bool second_blackjack = data.players_[1].hand_.is_blackjack_;

    if (data.state_ == States::PlayersTurns) {
        EXPECT_TRUE(data.dealer_.hand_.cards_[1].is_face_down_);
        ASSERT_FALSE(first_blackjack && second_blackjack);

        const PlayerStates first_state =
            first_blackjack ? PlayerStates::Blackjack : PlayerStates::None;
        const PlayerStates second_state =
            second_blackjack ? PlayerStates::Blackjack : PlayerStates::None;
        const std::size_t current = first_blackjack ? 1 : 0;

        EXPECT_EQ(data.players_[0].state, first_state);
        EXPECT_EQ(data.players_[1].state, second_state);
        EXPECT_EQ(data.current_player_, current);
    } else {
        // Если блэкджек у обоих, раунд сразу завершается и дилер вскрывает
        // карты. Результаты уже подсчитаны.
        ASSERT_EQ(data.state_, States::End);
        EXPECT_FALSE(data.dealer_.hand_.cards_[1].is_face_down_);
        EXPECT_TRUE(first_blackjack);
        EXPECT_TRUE(second_blackjack);
        EXPECT_EQ(data.current_player_, std::size_t{0});
        EXPECT_TRUE(data.players_[0].state == PlayerStates::Blackjack ||
                    data.players_[0].state == PlayerStates::Draw);
        EXPECT_TRUE(data.players_[1].state == PlayerStates::Blackjack ||
                    data.players_[1].state == PlayerStates::Draw);
    }
}

TEST(GameTest, FullRoundAndNextRoundReset) {
    Game game;
    game.start(1);
    auto data = game.do_bet(100);
    ASSERT_EQ(data.error_, GameError::None);

    // При натуральном блэкджеке раунд завершается сразу, без хода игрока.
    if (data.state_ == States::PlayersTurns) {
        data = game.stand();
        ASSERT_EQ(data.error_, GameError::None);
    }
    ASSERT_EQ(data.state_, States::End);
    EXPECT_FALSE(data.dealer_.hand_.cards_[1].is_face_down_);
    EXPECT_NE(data.players_[0].state, PlayerStates::None);

    const int balance_after_round = data.players_[0].balance_;
    data = game.next_round();
    ASSERT_EQ(data.error_, GameError::None);
    EXPECT_EQ(data.state_, States::Betting);
    EXPECT_EQ(data.current_player_, std::size_t{0});
    EXPECT_TRUE(data.dealer_.hand_.cards_.empty());
    EXPECT_TRUE(data.players_[0].hand_.cards_.empty());
    EXPECT_EQ(data.players_[0].bet_, 0);
    EXPECT_EQ(data.players_[0].state, PlayerStates::None);
    EXPECT_EQ(data.players_[0].balance_, balance_after_round);
}

TEST(GameTest, HitUntilBustOrTwentyOneEndsPlayerTurn) {
    Game game;
    game.start(1);
    auto data = game.do_bet(100);

    while (data.state_ == States::PlayersTurns) {
        data = game.hit();
        ASSERT_EQ(data.error_, GameError::None);
    }

    EXPECT_EQ(data.state_, States::End);
    EXPECT_TRUE(data.players_[0].hand_.is_bust ||
                data.players_[0].hand_.total_ == TOTAL_FOR_BLACKJACK);
}