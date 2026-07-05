#include<bits/stdc++.h>
#define ll long long
using namespace std;
int ak,cs;
int n,m;
ll a[266],b[266];
ll c[1145];
int start,last;
struct Back
{
    ll a,b;
    int op;
}t[266];
bool check()
{
    bool j2=true;
    for(int i=start;i<=last;i++)
        if(c[i]!=b[i-start+1])
        {
            j2=false;
            break;
        }
    return j2;
}
bool zdsny;//controll cout<<"No"
bool jntm;//controll dfs end
void dfs(int l)
{
    if(l==m)
    {
        if(check())
        {
            zdsny=true;jntm=true;
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)
                cout<<t[i].op<<" ";
            cout<<"\n";
        }
        return;
    }

    c[last+1]=c[start]^c[start+1];//op1
    t[n-l+1].a=c[start];t[n-l+1].b=c[start+1];
    start+=2;last++;
    t[n-l+1].op=1;
    dfs(l-1);
    if(jntm) return;
    start-=2;last--;
    c[start]=t[n-l+1].a;c[start+1]=t[n-l+1].b;

    c[start-1]=c[last]^c[last-1];//op2
    t[n-l+1].a=c[last];t[n-l+1].b=c[last-1];
    start--;last-=2;
    t[n-l+1].op=2;
    dfs(l-1);
    if(jntm) return;
    start++;last+=2;
    c[last]=t[n-l+1].a;c[last-1]=t[n-l+1].b;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>ak>>cs;
    while(cs--)
    {
        cin>>n>>m;
        start=400;last=400+n-1;
        zdsny=false;jntm =false;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            c[start+i-1]=a[i];
        }
        for(int i=1;i<=m;i++) cin>>b[i];
        dfs(n);
        if(!zdsny) cout<<"No\n";
    }
    return 0;
}
