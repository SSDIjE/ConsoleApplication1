#include <iostream>
using namespace std;
int zal()
{
    char mesto[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << mesto[i][j]<< " ";
        }
        cout << '\n';
    }
   
    return 1;
}

int main()
{
    zal();
}