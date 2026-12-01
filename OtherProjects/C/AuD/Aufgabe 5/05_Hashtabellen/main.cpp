#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <filesystem>
#include <span>
#include <map>
#include <sstream>
#include <vector>

#include "WordHash.h"
#include "WordHashItem.h"
#include "WordHashOpen.hpp"

extern "C" {
#include "Zeitmessung.h"
}

#undef DEBUG
#define DEBUG

using namespace std;

void purgeString(string& text)
{
    size_t result=0;
    while((result=text.find_first_not_of("abcdefghijklmnopqrstuvwxyz"
                "äöüß"
                "ABCDEFGHILJKLMNOPQRSTUVWXYZ"
                "ÄÖÜ"))!=string::npos)
    {
        text.erase(result, 1);
    }
}

static std::vector<std::string> generateRandomWords(int amount) {
    std::vector<std::string> out;
    out.reserve(amount);

    constexpr int avgLen = 10;

    auto randomWord = [](int len) {
        std::ostringstream out;

        while (len--) {
            out << 'a';
        }

        return out.str();
    };

    for (int len = amount/2; amount; --amount, ++len) {
        out.push_back(randomWord(len));
    }

    return out;
}

static void outputRandomFile(const std::span<const std::string> words, size_t amount) {
    std::ofstream out {"../random.txt"};

    while (amount--) {
        out << words[rand()%words.size()] << ' ';
    }
}

static void outputCollisions(const std::map<int, int>& collisions) {
    ofstream collisionDepths {"../collisions.txt"};
    collisionDepths << "Depth" << ',' << "Frequency" << '\n';

    for (auto[key, value] : collisions) {
        if (key == 0) continue;
        collisionDepths << key << ',' << value << '\n';
    }
}

int main()
{
    using Path = std::filesystem::path;
    // for measurements...
    t_stopwatch MyClock;
    __attribute__((unused)) t_timevalue ProcessingTime;
#ifdef DEBUG
    size_t CollisionDepth=0;
#endif // DEBUG
    // Create hash table object with some size
    WordHashOpen Myhash(32768);

    const Path path {"../"};
    // Open inut data as a stream
    fstream source(path / "deu_Lutherbibel_1912.txt");
    //outputRandomFile(generateRandomWords(10), 700323);
    //fstream source {path / "random.txt"};
    //fstream source(path / "deu_Lutherbibel_1912_10.txt");

    std::map<int, int> collisions {};
    // a buffer for storing incoming words
    string word;

    startStopwatch(&MyClock);
    while (source >> word)
    {
        purgeString(word);
        if (Myhash[word])
        {
            if (Myhash[word]->getText()==word)
            {
                ++(*Myhash[word]);
            }
            else
            {
#ifdef DEBUG
                cout << "Unhandled collision: " << word << "<-->" << Myhash[word]->getText() << endl;
#endif // DEBUG
                //Normally here we would have to stop, e.g. throw 42;
            }

        }
        else
        {
            Myhash[word]=new WordHashItem(word);
        }
#ifdef DEBUG
        size_t temp=Myhash.pollLastCollisionDepth();
        collisions[temp]++;
        if (temp>CollisionDepth)
        {
            CollisionDepth=temp;
        cout << CollisionDepth << endl;
        }
#endif // DEBUG
    }
    ProcessingTime=evaluateStopwatch(&MyClock);
    size_t belegt=0;
    size_t unbelegt=0;
    WordHashItem* MaxWord=nullptr;
    for (size_t i=0; i< Myhash.getTablesize(); i++)
    {
        if (Myhash[i])
        {
            belegt++;
            if (!MaxWord)
            {
                MaxWord=Myhash[i];
            }
            if (Myhash[i]->getCnt()>MaxWord->getCnt())
            {
                MaxWord=Myhash[i];
            }
        }
        else
        {
            unbelegt++;
        }
    }
    cout << "Der Maximalwert für size_t ist " << hex << SIZE_MAX
         << dec << " --- " << SIZE_MAX << "." << endl;
    cout << "Der Hash enthält " << belegt << " belegte Elemente ("
         << belegt*100.0/(belegt+unbelegt) << "%)." << endl;
    cout << "Das häufigste Wort ist: '" << MaxWord->getText() << "'." << endl;
#ifndef DEBUG
    cout << "Processing time: " << ProcessingTime/1000000.0 << " ms" << endl;
#endif // DEBUG

    outputCollisions(collisions);
    return 0;
}
