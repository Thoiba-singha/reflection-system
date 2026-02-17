# 🗑️  C++ Compile-Time Static Reflection


This Reflection is designed to be:  
- **Safe** → to detect unsafe property in compile time 


---

- **Reflection Macros**  
- `FIELD(...) || G_FIELD(...)`
- `VCLASS() || VSTRUCT() || VUNION() || VENUM `

---


**C++ - Example usage:**
```c

#include "meta/reflection.hpp"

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
    FIELD((std::string_view), username2)

    FIELD((Status), account_status, Status::Active)
    FIELD((float*), debug_ptr,nullptr) // Must be nullptr
    FIELD((std::shared_ptr<User>), db)
    FIELD((std::vector<User*>), allies2) // Allowed, but no pointer validation (raw pointers in containers are not validated)

    
};

VUNION(VariantData)
    FIELD((int), iVal)
    FIELD((float), fVal)
    FIELD((long), lVal, 0L)
};

int main() {
    meta::inspect<User>();
  
    return 0;
}

```
