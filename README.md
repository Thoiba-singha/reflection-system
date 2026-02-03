# 🗑️  C++ Compile-Time Static Reflection


This Reflection is designed to be:  
- **Safe** → to detect unsafe property in compile time 


---

- **Reflection Macros**  
- `FIELD(...) || FIELD_T(...)`  

---

**Importants**
`
 ================================ COMMA PROBLEM ============================

 The C preprocessor splits macro arguments on commas before it sees <>.
 So example  array<type, size> || map<string, int>  is always two tokens to the preprocessor.
 No macro can shield this — it is a fundamental preprocessor limitation.

 Solution: FIELD_T(alias, name, full_type...)
   alias  = the using-name (first arg,  no commas)
   name   = the field name (second arg, no commas)
   ...    = the actual type (everything after — commas are fine here
            because __VA_ARGS__ gobbles the rest)

 Examples:
   FIELD_T(ScoreMap,  scores,  std::map<std::string, int>)
   FIELD_T(Arr,      arr, std::array<float, 4>)
   FIELD(int, hp)                          // single-param types: no alias needed

`

---

**C++ - Example usage:**
```c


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
       FIELD(std::unique_ptr<Database>*, inv)
       FIELD(std::shared_ptr<Database>, db)
       FIELD(std::vector<Player*>, allies)
       FIELD_T(_NestedVMV, nested, std::vector<std::map<std::string, std::vector<int>>>)
};

int main()
{
    Database database;
    Player player;
    player.hp = 40;
  
    return 0;
}

```
