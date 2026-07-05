#include<bits/stdc++.h>
using namespace std;
array <int,25> ln;
array <int,25> lm;
array <int,25> lc;
int n,m;
bool check()
int main()
{
    int c,t;
    scanf("%d%d",&c,&t);
    while(t--)
    {
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&ln[i]);
        for(int i=1;i<=m;i++) scanf("%d",&lm[i]);
        if(n==m)
        {
            for(int i=1;i<=n;i++)
                if(ln[i]!=lm[i])
                {
                    cout<<"No\n";
                }
        }
    }
}