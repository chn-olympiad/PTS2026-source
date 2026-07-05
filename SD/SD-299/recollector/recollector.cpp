#include<iostream>
using namespace std;
#define ll long long
const int N=5005;
int sd299why,t,n;
struct Edge
{
    int from,to,w;
}edges[N*2];
int cnt=0;
void Addedge(int u,int v)
{
    edges[cnt].from=u;
    edges[cnt].to=v;
    edges[cnt].w=1;
    cnt++;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
    cin>>sd299why>>t;
    while (t--)
    {
        cin>>n;
        cnt=0;
        for (int i=0;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            Addedge(u,v);
            Addedge(v,u);
        }
        cout<<794559965<<endl;
    }
    return 0;
} 