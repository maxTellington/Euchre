#include "Player.hpp"
using namespace std;
#include <assert.h>
#include <algorithm>

class SimplePlayer: public Player
{
    public:
    SimplePlayer(const string nameIn)
    :name(nameIn)
    {

    }

    const std::string & get_name() const override
    {
        return name;
    }
    //REQUIRES player has less than MAX_HAND_SIZE cards
    //EFFECTS  adds Card c to Player's hand
    void add_card(const Card &c) override
    {
        hand.push_back(c);
        sort(hand.begin(), hand.end());
    }

    //REQUIRES round is 1 or 2
    //MODIFIES order_up_suit
    //EFFECTS If Player wishes to order up a trump suit then return true and
    //  change order_up_suit to desired suit.  If Player wishes to pass, then do
    //  not modify order_up_suit and return false.
    bool make_trump(const Card &upcard, bool is_dealer,
                          int round, Suit &order_up_suit) const override
    {
        int highCards = 0;
        if(round == 1)
        {
            for(int i = 0; i < hand.size(); i ++)
            {
                if(hand[i].is_face_or_ace() && hand[i].is_trump(upcard.get_suit()))
                    highCards++;
            }
            if(highCards>=2)
            {
                order_up_suit = upcard.get_suit();
                return true;
            }
            else
                return false;
        }
        else if(is_dealer)
        {
            order_up_suit = Suit_next(upcard.get_suit());
                return true;
        }
        else
        {
            for(int i = 0; i < hand.size(); i ++)
            {
                if(hand[i].is_face_or_ace() && 
                    hand[i].is_trump(Suit_next(upcard.get_suit())))
                {
                    order_up_suit = Suit_next(upcard.get_suit());
                    return true;
                }
            }
            return false;
        }
    }
    
    //REQUIRES Player has at least one card
    //EFFECTS  Player adds one card to hand and removes one card from hand.
    void add_and_discard(const Card &upcard) override
    {
        int minIdx = 0;
        add_card(upcard);
        for(int i = 0; i < hand.size(); i++)
        {
            if(Card_less(hand[i], hand[minIdx], upcard.get_suit()))
                minIdx = i;
        }
        hand.erase(hand.begin() + minIdx);
    }

  //REQUIRES Player has at least one card
  //EFFECTS  Leads one Card from Player's hand according to their strategy
  //  "Lead" means to play the first Card in a trick.  The card
  //  is removed the player's hand.
  Card lead_card(Suit trump) override
  {
    Card output;
    int maxIdx = 0;
    int maxTrump = 0;
    int trumps = 0;
    for(int i = 0; i < hand.size(); i++)
    {
        if(hand[i].is_trump(trump))
        {
            
            if(Card_less(hand[maxTrump], hand[i], trump))
            {
                maxTrump = i;
            }
            trumps++;
            
        }
        else 
        {
            if(hand[maxIdx] < hand[i])
                maxIdx = i;
        }
    }
    if(trumps == hand.size())
    {
        Card output = hand[maxTrump];
        hand.erase(hand.begin() + maxTrump);
        return output;
    }
    else    
    {
        Card output = hand[maxIdx];
        hand.erase(hand.begin() + maxIdx);
        return output;
    }
  }

  //REQUIRES Player has at least one card
  //EFFECTS  Plays one Card from Player's hand according to their strategy.
  //  The card is removed from the player's hand.
  Card play_card(const Card &led_card, Suit trump) override
  {
    Card output;
    int suitMax;
    int nonMin = 0;
    int suits = 0;
    int outputIdx;
    Suit ledSuit;
    Suit curSuit;
    if(led_card.is_left_bower(trump))
        ledSuit = trump;
    else
        ledSuit = led_card.get_suit();
    for(int i = 0; i < hand.size(); i++)
    {
        if(hand[i].is_left_bower(trump))
            curSuit = trump;
        else
            curSuit = hand[i].get_suit();
        if(curSuit == ledSuit)
        {
            if(suits == 0 ||Card_less(hand[suitMax], hand[i], led_card, trump))
                suitMax = i;
            suits++;
        }
    }

    if(suits == 0)
    {
        for(int i = 0; i < hand.size(); i++)
        {
            if(Card_less(hand[i], hand[nonMin], led_card, trump))
                nonMin = i;
        }

        output = hand[nonMin];
        outputIdx = nonMin;
    }
    else
    {
        output = hand[suitMax];
        outputIdx = suitMax;
    }
    hand.erase(hand.begin() + outputIdx);
    return output;
    }

    void print_hand() const 
    {
        for (size_t i=0; i < hand.size(); ++i)
            cout << "Human player " << name << "'s hand: "
            << "[" << i << "] " << hand[i] << "\n";
    }

  private:
  static const int MAX_HAND_SIZE = 5;
  vector<Card> hand;
  string name;
};

class HumanPlayer: public Player
{

    public:
    HumanPlayer(const string nameIn)
    :name(nameIn)
    {

    }

    const std::string & get_name() const override
    {
        return name;
    }

    //REQUIRES player has less than MAX_HAND_SIZE cards
    //EFFECTS  adds Card c to Player's hand
     void add_card(const Card &c) override
    {
        hand.push_back(c);
        std::sort(hand.begin(), hand.end());

    }

  //REQUIRES round is 1 or 2
  //MODIFIES order_up_suit
  //EFFECTS If Player wishes to order up a trump suit then return true and
  //  change order_up_suit to desired suit.  If Player wishes to pass, then do
  //  not modify order_up_suit and return false.
   bool make_trump(const Card &upcard, bool is_dealer,
                          int round, Suit &order_up_suit) const override
    {
        print_hand();
        cout << "Human player " << name << ", please enter a suit, or \"pass\":\n";

        string decision;
        cin >> decision;

        if (decision != "pass") 
        {
            order_up_suit = string_to_suit(decision);
            return true;
        }
        else 
            return false;   
    }

  //REQUIRES Player has at least one card
  //EFFECTS  Player adds one card to hand and removes one card from hand.
    void add_and_discard(const Card &upcard) override
    {
        print_hand();
        cout << "Discard upcard: [-1]\n";
        cout << "Human player " << name << ", please select a card to discard:\n";

        string decision;
        cin >> decision;
        int decNum = stoi(decision);
        if(decNum != -1)
        {
            hand.erase(hand.begin() + decNum);
            add_card(upcard);
        }

    }

  //REQUIRES Player has at least one card
  //EFFECTS  Leads one Card from Player's hand according to their strategy
  //  "Lead" means to play the first Card in a trick.  The card
  //  is removed the player's hand.
    Card lead_card(Suit trump) override
    {
        print_hand();
        cout << "Human player " << name << ", please select a card:\n";
        
        string decision;
        cin >> decision;
        int decNum = stoi(decision);
        Card output = hand[decNum];
        hand.erase(hand.begin() + decNum);
        return output;
    }

  //REQUIRES Player has at least one card
  //EFFECTS  Plays one Card from Player's hand according to their strategy.
  //  The card is removed from the player's hand.
    Card play_card(const Card &led_card, Suit trump) override
    {
        print_hand();
        cout << "Human player " << name << ", please select a card:\n";

        string decision;
        cin >> decision;
        int decNum = stoi(decision);
        Card output = hand[decNum];
        hand.erase(hand.begin() + decNum);
        return output;
    }

    void print_hand() const {
    for (size_t i=0; i < hand.size(); ++i)
    cout << "Human player " << name << "'s hand: "
         << "[" << i << "] " << hand[i] << "\n";
}

  private:
  vector<Card> hand;
  string name;
};

Player * Player_factory(const std::string &name, const std::string &strategy) 
{
    // We need to check the value of strategy and return 
  // the corresponding player type.
  if (strategy == "Simple") 
  {
    // The "new" keyword dynamically allocates an object.
    return new SimplePlayer(name);
  }
  else
  {
    return new HumanPlayer(name);
  }
  // Repeat for each other type of Player
  // Invalid strategy if we get here
  
}

std::ostream & operator<<(std::ostream &os, const Player &p)
{
    os << p.get_name();
    return os;
}