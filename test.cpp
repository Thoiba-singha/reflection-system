
#include "meta/reflection.hpp"

struct Database{
       FIELD_T(_ScoreMap, scores, std::map<std::string, int>)
       FIELD(std::set<std::string>, tags)
       FIELD_T(_RankNames, rank_names, std::multimap<int, std::string>)
       FIELD(std::multiset<int>, duplicates)
       FIELD_T(_Arrays, arrays, std::array<float, 4>)
};

class Player{
public:
       FIELD(int, hp)
       FIELD(std::string, name)
       FIELD(int*, ptr, nullptr)
       FIELD(std::unique_ptr<Database>, inv)
       FIELD(std::shared_ptr<Database>, db)
       FIELD(std::vector<Player*>, allies)
       FIELD_T(_NestedVMV, nested, std::vector<std::map<std::string, std::vector<int>>>)
};

int main()
{
    Database datbase;
    Player player;
    player.hp = 40;
  
    return 0;
}