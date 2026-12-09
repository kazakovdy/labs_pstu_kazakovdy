#include <iostream>
#using namespace std;
void Show(Stack* MyStack)
{
    Node* temp -> MyStack.head;
    while (temp!= NULL)
    {
        cout<<temp->data<<" ";
        temp = temp -> next_ptr;
    }
    return 0;
}