#include "meta/reflection.hpp"
#include <string_view>
#include <memory>
#include <iostream>
#include <array>
#include <vector>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>

SET_GLOBAL_REFLECTION_ANCHOR // compulsory for G_FIELD

// 1. Reflected Global
//G_FIELD((std::vector<std::string>), g_PlayerNames, { "Alice", "Bob" })
//G_FIELD((int*), g_GlobalCounter, nullptr) // Must be nullptr

// 2. Reflected Enum
VENUM(Status,
    Active,
    Inactive,
    Suspended
)
// 1. Enum Reflection
VSTRUCT(Node)
    G_FIELD((std::vector<std::string>), g_PlayerNames, { "Alice", "Bob" })
    G_FIELD((int*), g_GlobalCounter, nullptr) // Must be nullptr

// Note G_FIELD also work inside but 
//meta::inspect<Node>(); // it will not print
};
// 3. Reflected Class
VCLASS(User)
private:
    FIELD((std::string), password, "1234")
public:
    User() {
        std::cout << "User contructor\n";
    }
    ~User() {
        std::cout << "User destructor\n";
    }

    FIELD((bool), isAdmin, false)
    FIELD((std::vector<int>), scores, { 100, 200 })
    FIELD((int), id, 101)
    FIELD((int), id2)
    FIELD((std::unique_ptr<int>), u)
    FIELD((std::array<float, 3>), arr)
    FIELD((std::string_view), username, "GUEST")
    FIELD((std::string_view), username2)

    FIELD((Status), account_status, Status::Active)
    FIELD((float*), debug_ptr,nullptr) // Must be nullptr
    FIELD((std::shared_ptr<User>), db)
    FIELD((std::vector<User>*), allies, nullptr)
    FIELD((std::vector<User*>), allies2) // Allowed, but no pointer validation (raw pointers in containers are not validated)

    FIELD((std::vector<std::map<std::string, std::vector<int>>>), nested)
    FIELD((std::set<std::string>), tags)
    FIELD((std::multimap<int, std::string>), rank_names)
    FIELD((std::multiset<int>), duplicates)
};

VUNION(VariantData)
    FIELD((int), iVal)
    FIELD((float), fVal)
    FIELD((long), lVal, 0L)
};

int main() {
    User user;
    user.id2 = 202;
    user.username2 = "Alice";
    std::cout << "User ID: " << user.id << ", Username: " << user.username << ", Status: " << static_cast<int>(user.account_status) << std::endl;
    std::cout << "User ID2: " << user.id2 << ", Username2: " << user.username2 << std::endl;
    meta::inspect<Status>();
    meta::inspect<User>();
    meta::inspect<VariantData>();
    return 0;
}