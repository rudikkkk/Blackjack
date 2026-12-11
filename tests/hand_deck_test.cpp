#include <gtest/gtest.h>

#include "Deck.hpp"
#include "Hand.hpp"
#include "Player.hpp"
#include "constants.hpp"

using namespace backend;

TEST(CardTest, ValuesAreCalculatedCorrectly) {
    EXPECT_EQ(Card(Rank::Two, Suit::Hearts).value(), 2);
    EXPECT_EQ(Card(Rank::Seven, Suit::Diamonds).value(), 7);
    EXPECT_EQ(Card(Rank::Ten, Suit::Clubs).value(), 10);
    EXPECT_EQ(Card(Rank::Jack, Suit::Spades).value(), 10);
    EXPECT_EQ(Card(Rank::Queen, Suit::Hearts).value(), 10);
    EXPECT_EQ(Card(Rank::King, Suit::Clubs).value(), 10);
    EXPECT_EQ(Card(Rank::Ace, Suit::Spades).value(), 11);
}

TEST(HandTest, CalculatesSimpleTotalAndBust) {
    Hand hand;
    hand.add(Card(Rank::Ten, Suit::Hearts));
    hand.add(Card(Rank::Seven, Suit::Clubs));

    EXPECT_EQ(hand.get_total(), 17);
    EXPECT_FALSE(hand.is_bust());

    hand.add(Card(Rank::Six, Suit::Spades));
    EXPECT_EQ(hand.get_total(), 23);
    EXPECT_TRUE(hand.is_bust());
}

TEST(HandTest, AdjustsAcesFromElevenToOne) {
    Hand hand;
    hand.add(Card(Rank::Ace, Suit::Hearts));
    hand.add(Card(Rank::Nine, Suit::Clubs));
    EXPECT_EQ(hand.get_total(), 20);

    // Второй туз должен посчитаться за 1 (11 + 9 + 1 = 21),
    // но это не натуральный блэкджек.
    hand.add(Card(Rank::Ace, Suit::Spades));
    EXPECT_EQ(hand.get_total(), 21);
    EXPECT_FALSE(hand.is_blackjack());

    // Добавление 10 переводит оба туза в 1 (1 + 9 + 1 + 10 = 21).
    hand.add(Card(Rank::Ten, Suit::Diamonds));
    EXPECT_EQ(hand.get_total(), 21);
    EXPECT_FALSE(hand.is_bust());
}

TEST(HandTest, DetectsBlackjackAndIgnoresFaceDownCard) {
    Hand hand;
    hand.add(Card(Rank::Ace, Suit::Spades));
    Card hidden_king(Rank::King, Suit::Hearts);
    hidden_king.is_face_down_ = true;
    hand.add(hidden_king);

    // Закрытая карта не учитывается до вскрытия.
    EXPECT_EQ(hand.get_total(), 11);

    hand.clear();
    EXPECT_EQ(hand.get_total(), 0);
    EXPECT_TRUE(hand.get_cards().empty());

    // Натуральный блэкджек на двух открытых картах.
    hand.add(Card(Rank::Ace, Suit::Spades));
    hand.add(Card(Rank::King, Suit::Hearts));
    EXPECT_EQ(hand.get_total(), 21);
    EXPECT_TRUE(hand.is_blackjack());
}

TEST(DeckTest, DealsFullShoeAndResetsWhenEmpty) {
    Deck deck;
    const int total_cards = N_DECKS * CARDS_IN_DECK;

    for (int i = 0; i < total_cards; ++i) {
        EXPECT_NO_THROW({
            Card c = deck.get_card();
            (void)c;
        });
    }

    // 105-я карта должна автоматически пересобрать и перетасовать шуз.
    EXPECT_NO_THROW({
        Card extra = deck.get_card();
        (void)extra;
    });
}

TEST(PlayerTest, CanBetAndCanHitChecks) {
    Player player;
    EXPECT_TRUE(player.can_bet(START_BALANCE));
    EXPECT_FALSE(player.can_bet(START_BALANCE + 1));

    player.add(Card(Rank::Ace, Suit::Hearts));
    player.add(Card(Rank::King, Suit::Clubs));
    EXPECT_FALSE(player.can_hit());
}
