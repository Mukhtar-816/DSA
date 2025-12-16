#include <iostream>
using namespace std;

class Ticket
{
public:
    char Category;
    char Priority;
    int Price;
    int Count;
    Ticket *next;
    Ticket(char Cat, char Pri, int _Price) : Category(Cat), Priority(Pri), Price(_Price), Count(0), next(nullptr) {};
    Ticket() : next(nullptr) {};
};

class Manangement
{
public:
    Ticket **table;
    int size;

    Manangement(int size = 10)
    {
        table = new Ticket *[size];
        for (int i = 0; i < size; i++)
        {
            table[i] = nullptr;
        }
    };

    int Hash(char Ch)
    {
        return Ch % size;
    };

    void InsertTicket(char Cat, char Pri, int Price)
    {
        Ticket *newTicket = new Ticket(Cat, Pri, Price);
        int index = Hash(Cat);

        if (table[index] == nullptr)
        {
            table[index] = newTicket;
        }
        else
        {
            Ticket *temp = table[index];
            while (temp->next != nullptr)
            {
                temp = temp->next;
            };
            temp->next = newTicket;
        };
        table[index]->Count += 1;
    };


    void DeleteTicket(int Cat) {
        int index = Hash(Cat);
        Ticket *temp = table[index];
        Ticket *largest = table[index];
        if (largest->Priority != 'H'){
            while (temp->next != nullptr){
            if ( temp->Priority == 'H') {
                largest = temp;
            };
            temp = temp->next;
        };
        }
        Ticket *temp2 = largest->next;
        Ticket *temp3 = table[index];
        while(temp3->next != nullptr){
            if (temp3->Priority == temp2->Priority) {
                break;
            }
            temp3=temp3->next;
        };

        temp3->next = temp2;
        delete largest;
        table[index]->Count -=1;
    };

    void getTicketCount(char cat)
    {
        int index = Hash(cat);
         cout << table[index]->Count << endl;
    }
};

int main()
{
    Manangement M;

    M.InsertTicket('A', 'L', 100);
    M.InsertTicket('A', 'M', 200);
    M.InsertTicket('A', 'H', 300);
    M.InsertTicket('A', 'L', 400);

    M.getTicketCount('A');

    M.DeleteTicket('A');

    M.getTicketCount('A');
}