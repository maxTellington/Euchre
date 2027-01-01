#include <iostream>
#include "Player.hpp"
#include "Pack.hpp"
#include <cassert>
#include <fstream>
using namespace std;

class Game 
{
  public:

  Game(vector<Player*> players, int points, bool shuffle)
  :players(players), pointsNeeded(points), shuffles(shuffle), 
  dealer(0), team1Points(0), team2Points(0), hand(0)
  {
    pack = Pack();
  }

  void deal()
  {
    for(int i = 0; i < 2; ++i)
    {
      for(int p = 1; p <= 4; ++p)
      {
        if((i == 0 && p%2 == 1  )||( i == 1 && p%2 == 0))
        {
          players[(p+dealer)%4]->add_card(pack.deal_one());
          players[(p+dealer)%4]->add_card(pack.deal_one());
          players[(p+dealer)%4]->add_card(pack.deal_one());
        }
        else
        {
          players[(p+dealer)%4]->add_card(pack.deal_one());
          players[(p+dealer)%4]->add_card(pack.deal_one());
        }
      }
    }
  }

  pair<Suit, int> make_trump()
  {
    Card up = pack.deal_one();
    cout<< up << " turned up" << endl;

    Suit trump = up.get_suit();
    for(int i = 1; i <= 2; ++i)
    {
      for(int p = dealer + 1; p <= dealer + 4; ++p)
      {
        if(players[(p)%4]->make_trump(up, (p)%4 == dealer, i, trump))
        {   
          cout << players[(p)%4]->get_name() << " orders up " << trump << endl;
          cout << "\n";

          if(i == 1)
            players[dealer]->add_and_discard(up);

          return {trump, ((p)%4)%2};
        }
        cout << players[(p)%4]->get_name() << " passes" << endl;
      }
    }
    assert(false);
    cout << players[(dealer)%4]->get_name() << " orders up " << trump << endl;
    return {SPADES, -1};
  }

  void trick(int &tricks1, int & tricks2, int & winner, Suit trump)
  {
      vector<Card> cards;
      Card high;
      Card led = players[winner]->lead_card(trump);
      cards.push_back(led);
      high = led;
      Card played;


      for(int p = winner; p < winner+4; ++p)
      {
        if(p == winner)
          cout << led << " led by " << players[winner]->get_name() << endl;
        else
        {
          played = players[p%4]->play_card(led, trump);
          cout << played << " played by " << players[p%4]->get_name() << endl;
          cards.push_back(played);
        }
      }

      int newWinner = 0;
      for(int i = 0; i < 4; ++i)
      {
        if(Card_less(high, cards[i], led, trump))
        {
          high = cards[i];
          newWinner = i;
        }
      }

      cout << players[(newWinner+winner)%4]->get_name()
       << " takes the trick" << endl;
       cout << "\n";

      if(((newWinner+winner)%4)%2 == 0)
        tricks1++;
      else
        tricks2++;
      winner = (newWinner+winner)%4;
  }

  void play_hand()
  {
    shuffle();
    cout << "Hand " << hand << endl;
    cout << players[dealer]->get_name() << " deals" << endl;

    int tricks1 = 0;
    int tricks2 = 0;
    int winner = (dealer+1)%4;
    deal();
    auto[trump, orderedTeam] = make_trump();
    
    for(int i = 1; i <= 5; ++i)
    {
      trick(tricks1, tricks2, winner, trump);
    }
    if(tricks1 > tricks2)
    {
      cout << players[0]->get_name() << 
        " and " << players[2]->get_name() << " win the hand" << endl;
      if(orderedTeam == 0)
      {
        if(tricks1 != 5)
          team1Points++;
        else
        {
          cout << "march!"<< endl;
          team1Points+=2;
        }
      }
      else
      {
        cout << "euchred!"<< endl;
        team1Points+=2;
      }
    }
    else
    {
      cout << players[1]->get_name() << 
        " and " << players[3]->get_name() << " win the hand" << endl;
      if(orderedTeam == 1)
      {
        if(tricks2 != 5)
          team2Points++;
        else
        {
          cout << "march!"<< endl;
          team2Points+=2;
        }
      }
      else
      {
        cout << "euchred!"<< endl;
        team2Points+=2;
      }
    }

    cout << players[0]->get_name() << 
    " and " << players[2]->get_name() << " have " << team1Points << " points" << endl; 

    cout << players[1]->get_name() << 
    " and " << players[3]->get_name() << " have " << team2Points << " points" << endl; 
    dealer = (dealer+1)%4;

    cout<< "\n";
    hand++;
  }
  void shuffle()
  {
    if(shuffles)
      pack.shuffle();
    else
      pack.reset();
  }
  void play()
  {
    while(team1Points < pointsNeeded && team2Points < pointsNeeded)
    {
      play_hand();
    }

    if(team1Points > team2Points)
      cout << players[0]->get_name() << " and " 
      << players[2]->get_name() << " win!"<< endl; 
    else
      cout << players[1]->get_name() << " and " 
      << players[3]->get_name() << " win!"<< endl;
  }

 private:
  vector<Player*> players;
  Pack pack; 
  int pointsNeeded;
  bool shuffles;
  int dealer;
  int team1Points;
  int team2Points;
  int hand;
};



int main(int argc, char **argv) {
  // Read command line args and check for errors
  if(argc != 12 ||stoi(argv[3]) <1 || stoi(argv[3]) > 100 
  || (string(argv[2]) != "shuffle" && string(argv[2]) != "noshuffle")
  || (string(argv[5]) != "Simple" && string(argv[5]) != "Human")
  || (string(argv[7]) != "Simple" && string(argv[7]) != "Human")
  || (string(argv[9]) != "Simple" && string(argv[9]) != "Human")
  || (string(argv[11])!= "Simple" && string(argv[11]) != "Human"))
  {
    cout << "Usage: euchre.exe PACK_FILENAME [shuffle|noshuffle] "
     << "POINTS_TO_WIN NAME1 TYPE1 NAME2 TYPE2 NAME3 TYPE3 "
     << "NAME4 TYPE4" << endl;
     return -1;
  }

  ifstream fin (argv[1]);
  if(!fin.is_open())
  {
    string pack_filename = argv[1];
    // Assume pack_filename is a variable containing
    // the specified pack filename from argv
    cout << "Error opening " << pack_filename << endl;
    return -1;
  }

  vector<Player*> players;

  for(int i = 4; i <= 10; i+=2)
  {
    Player * p = Player_factory(argv[i], argv[i+1]);
    players.push_back(p);
  }
  for(int i = 0; i < 12; ++i)
  {
    cout << string(argv[i]) << " ";
  }
  cout << "\n";
  Game match = Game(players, stoi(argv[3]), string(argv[2]) == "shuffle");
  match.play();

  for (int i = 0; i < players.size(); ++i) 
  {
    delete players[i];
  }
}