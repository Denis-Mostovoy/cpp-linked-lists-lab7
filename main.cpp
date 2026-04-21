#include <iostream>
#include <string>
#include "LinkedLists.hpp"

int main() {
    try {
        std::cout << "--- Singly List Test ---" << std::endl;
        SinglyLinkedList<int> sList;
        sList.pushBack(10);
        sList.pushBack(20);
        sList.pushFront(5);
        std::cout << "List: " << sList << std::endl;

        std::cout << "\n--- Doubly List Test ---" << std::endl;
        DoublyLinkedList<std::string> dList;
        dList.pushBack("Hello");
        dList.pushBack("Lab7");
        std::cout << "List: " << dList << std::endl;

        std::cout << "\n--- Exception Test ---" << std::endl;
        std::cout << sList[100]; // Має викликати помилку

    } catch (const std::exception& e) {
        std::cerr << "Caught: " << e.what() << std::endl;
    }
    return 0;
}