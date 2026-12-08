#include <iostream>
using namespace std;
void PushStack(int data, Node* s)
{
    Element* e= new Element;
    e->data=data;
    e->next=s->head;
    s->head=e;
}
struct Element
{
    int data;
    Element* next;
};
struct Node
{
    Element * head;
};
int main()
{
    Node* MyNode=new Node;
    MyNode->head=NULL;
    int num;
    cin>>num;
    Element* e=MyNode->head;
    for (int i=0;i<num && e!=NULL;i++)
    {
        e=e->next;
    }
    cout<<e->data;
    return 0;
}