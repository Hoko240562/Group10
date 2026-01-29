#include <iostream>
#include "Menu.h"

using namespace std;

int main()
{
    // Khi đối tượng menu được tạo ra, nó sẽ tự động gọi 
    // UserRepository::loadBooks(libraryBooks) bên trong Constructor
    Menu menu; 

    // Chạy vòng lặp menu chính
    menu.doMenu(); 

    return 0;
}