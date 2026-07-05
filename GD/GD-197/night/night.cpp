#include <algorithm>
#include <fstream>
#include <bitset>
#include <string>
#include <vector>
#include <array>

#define fori(i,a,b) for(int i=(a);i<=(b);i++)
#define fori0(i,a,b) for(int i=(a);i<(b);i++)
#define ford(i,a,b) for(int i=(a);i>=(b);i--)
#define rgall(a) (a).begin(),(a).end()
#define rgany(a,l,r) (a).begin()+(l),(a).begin()+(r)
#define rgo1(a,n) rgany(a,1,((n)+1))
#define rgcnt(a,n) rgany(a,0,(n))

using namespace std;

ifstream cin("night.in");
ofstream cout("night.out");

array<int,251> va,vb;

int main(int argc,char* argv[])
{
    ios::sync_with_stdio(false);
    int testcnt;
    cin>>testcnt>>testcnt;
    while(testcnt--)
    {
        int n,m;
        cin>>n>>m;
        fori(i,1,n)
            cin>>va[i];
        fori(i,1,m)
            cin>>vb[i];
        if(m==1)
        {
            int a=0;
            fori(i,1,n)
                a^=va[i];
            if(a==vb[1])
            {
                cout<<"Yes\n";
                fori(i,2,n)
                    cout<<"1 ";
                cout<<endl;
            }
            else
                cout<<"No\n";
        }
        else if(m==2)
        {
            ;
        }
    }
    return 0;
}