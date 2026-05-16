#include <iostream>
#include "CampusSystem.h"
using namespace std;

int main() {
    CampusSystem* system = CampusSystem::getInstance();
    system->showMainMenu();
    delete system;
    return 0;
}
