#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int t = 1;
    cin >> t;
    while (t--)
    {
         ll x,y;
    if (!(cin >> x >> y))
        return;
    if(x%y==0)
        cout << "YES" << endl;
    else
        cout << "NO" << endl;
    }
    return 0;
}
