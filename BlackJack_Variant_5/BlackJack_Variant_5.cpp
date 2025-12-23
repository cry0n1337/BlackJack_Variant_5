#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <stdexcept>

using namespace std;

class Card {
public:
    enum Suit { HEARTS, DIAMONDS, CLUBS, SPADES };
    int value;
    Suit suit;

    Card(int v, Suit s) : value(v), suit(s) {}

    friend ostream& operator<<(ostream& os, const Card& c) {
        string val;
        if (c.value >= 6 && c.value <= 10)
            val = char('0' + c.value);
        else if (c.value == 11) val = "J";
        else if (c.value == 12) val = "Q";
        else if (c.value == 13) val = "K";
        else val = "A";

        string suitSymbol;
        switch (c.suit) {
        case HEARTS:   suitSymbol = "\u2665"; break;
        case DIAMONDS: suitSymbol = "\u2666"; break;
        case CLUBS:    suitSymbol = "\u2663"; break;
        case SPADES:   suitSymbol = "\u2660"; break;
        }
        os << val << suitSymbol;
        return os;
    }
};


class BustException : public runtime_error {
public:
    BustException() : runtime_error("Перебор!") {}
};

class Deck {
    vector<Card> cards;
public:
    Deck() {
        for (int d = 0; d < 4; ++d) {
            for (int s = 0; s < 4; ++s) {
                for (int v = 6; v <= 14; ++v) {
                    cards.emplace_back(v, (Card::Suit)s);
                }
            }
        }
        shuffle(cards.begin(), cards.end(), mt19937(random_device{}()));
    }

    Card draw() {
        Card c = cards.back();
        cards.pop_back();
        return c;
    }
};

class Player {
protected:
    vector<Card> hand;
public:
    virtual ~Player() = default;

    void take(Card c) { hand.push_back(c); }

    int score() const {
        int sum = 0, aces = 0;
        for (auto& c : hand) {
            if (c.value >= 11 && c.value <= 13) sum += 10;
            else if (c.value == 14) { sum += 11; aces++; }
            else sum += c.value;
        }
        while (sum > 21 && aces--) sum -= 10;
        return sum;
    }

    void show() const {
        for (auto& c : hand) cout << c << " ";
        cout << "(" << score() << ")\n";
    }

    void checkBust() const {
        if (score() > 21) throw BustException();
    }

    bool blackjack() const {
        return hand.size() == 2 && score() == 21;
    }

    const vector<Card>& getHand() const { return hand; }
};

class Dealer : public Player {
public:
    void play(Deck& deck) {
        while (score() < 17) {
            take(deck.draw());
        }
    }
};

class Game {
    Deck deck;
    Player player;
    Dealer dealer;

public:
    void run() {
        try {
            player.take(deck.draw());
            player.take(deck.draw());
            dealer.take(deck.draw());
            dealer.take(deck.draw());

            cout << "Ваши карты: ";
            player.show();

            cout << "Карта дилера: " << dealer.getHand()[0] << " ?\n";

            if (player.blackjack()) {
                cout << "БЛЕК-ДЖЕК! Победа!\n";
                return;
            }

            char cmd;
            while (true) {
                cout << "Взять карту? (y/n): ";
                cin >> cmd;
                if (cmd != 'y') break;
                player.take(deck.draw());
                player.show();
                player.checkBust();
            }

            dealer.play(deck);

            cout << "\nКарты дилера: ";
            dealer.show();

            if (dealer.score() > 21) {
                cout << "Дилер перебрал. Вы выиграли!\n";
            }
            else if (player.score() > dealer.score()) {
                cout << "Вы выиграли по очкам!\n";
            }
            else if (player.score() < dealer.score()) {
                cout << "Вы проиграли по очкам.\n";
            }
            else {
                cout << "Ровно.\n";
            }

        }
        catch (const BustException& e) {
            cout << e.what() << " Вы проиграли.\n";
        }
    }
};


int main() {
    setlocale(LC_ALL, "");
    Game game;
    game.run();
}
