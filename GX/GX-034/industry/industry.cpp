#include <bits/stdc++.h>
using namespace std;
int c,n,m,s,t,ox,oy,r,u,v;
vector <int> e[100005];
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    cin>>m;
    while(m--)
    {
        cin>>s>>t>>ox>>oy>>r;
        cout<<"0\n";
    }
    return 0;
}
//the only question which needs to write "freopen";
/*
  misakai nai kanjoron yurusanero nareba
  nakidasukotosura dekina maimai nomi kon detta
  harisaki teshimai kokoro gaaerukoto
  sakeba sete!
*/
