#include <string>
#include <vector>

#include "app/application.h"

int main() {
    Application application(std::vector<std::string>{"levels/level1.txt", "levels/level2.txt"});
    application.Run();
    return 0;
}