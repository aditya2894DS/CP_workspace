#include <bits/stdc++.h>
using namespace std;

struct LinkedList
{
    int data;
    LinkedList *nxtPtr; // should point to the next Node which is of type Linked list
};


int main()
{
    LinkedList llHead;
    llHead.data = 1;

    LinkedList llNode2;
    llNode2.data = 10;
    llNode2.nxtPtr = nullptr;

    llHead.nxtPtr = &llNode2; // llHead should store the address of  llNode2

    // inserting new node 
    // inserting in the beginning
    // inserting at the end
    // inserting in between

    // deleting node
    // deleting last node
    // deleting intermediate node
    // deleting entire list

    // getting the length



    // traversing through the list
    for (LinkedList *cur = &llHead; cur != nullptr; cur = cur->nxtPtr)
    {
        cout << cur->data << " ";
    }

    return 0;
}