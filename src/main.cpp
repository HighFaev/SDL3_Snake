#include "App.h"

#include <ctime>
#include <cstdlib>

int main() {
    srand(time(nullptr));
    App app;
    app.Start();

    return 0;
}