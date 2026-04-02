#include "dllist.h"
#include <string>
typedef struct
{
    int x;
    float y;
    char z;
} myStruct;
std::ostream &operator<<(std::ostream &os, const myStruct &s)
{
    os << s.x << " " << s.y << " " << s.z;
    return os;
}
bool operator==(const myStruct &a, const myStruct &b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
int main()
{
    dlList myList;

    // --- Append integers 1 to 15 ---
    for (int i = 1; i <= 15; ++i)
        myList.listAppend<int>(i);

    std::cout << "Printing forward:" << std::endl;
    myList.listPrint(forward);
    std::cout << std::endl;

    std::cout << "Printing backward:" << std::endl;
    myList.listPrint(backward);
    std::cout << std::endl;

    // --- Search and insert ---
    std::cout << "Searching value 15" << std::endl;
    Object *found = myList.searchNodeInList<int>(15);
    if (found != nullptr)
    {
        std::cout << "Found it! value: " << dynamic_cast<Node<int> *>(found)->data << std::endl;
        std::cout << "Inserting 7 after 15, and 8 before 15" << std::endl;
        myList.insertAfterNode<int>(found, 7);
        myList.insertBeforeNode<int>(found, 8);
    }
    else
        std::cout << "Not found!" << std::endl;

    myList.listPrint(forward);
    std::cout << std::endl;

    // --- Append strings ---
    std::cout << "Appending string \"foo\"" << std::endl;
    myList.listAppend<std::string>("foo");
    myList.listPrint(forward);
    std::cout << std::endl;

    std::cout << "Searching \"foo\"" << std::endl;
    std::string stringToFind = "foo";
    Node<std::string> *found1 = dynamic_cast<Node<std::string> *>(myList.searchNodeInList<std::string>(stringToFind));
    if (found1 != nullptr)
        std::cout << "Found it! value: " << found1->data << std::endl;

    std::cout << "Inserting \"bar\" after \"foo\", and 2.156 before \"foo\"" << std::endl;
    myList.insertAfterNode<std::string>(found1, "bar");
    myList.insertBeforeNode<float>(found1, 2.156);

    std::cout << "Printing backward:" << std::endl;
    myList.listPrint(backward);
    std::cout << std::endl;

    // --- Append myStruct ---
    std::cout << "Appending myStruct { 2026, 3.1415926, 'Z' }" << std::endl;
    myStruct structNode;
    structNode.x = 2026;
    structNode.y = 3.1415926;
    structNode.z = 'Z';
    myList.listAppend<myStruct>(structNode);
    myList.listPrint();
    std::cout << std::endl;

    // --- Delete node ---
    std::cout << "Deleting node with value 8" << std::endl;
    myList.deleteNode(myList.searchNodeInList<int>(8));
    myList.listPrint();

    return 0;
}
