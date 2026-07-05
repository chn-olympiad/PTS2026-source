#include "perm.h"
#include<bits/stdc++.h>
#define pi pair<int,int>
#define fi first
#define se second
#define mk make_pair
using namespace std;
const int N=3e4+5;
void init(int c,int t)
{
    //cerr<<c<<' '<<t<<endl;
}
int query(int l,int r);
int b[N],s[N],top,a[N];
bool vis[N];
vector<int> perm(int n)
{
    //cerr<<n<<endl;
    for(int i=0;i<n;i++) vis[i]=0;
    int p=-1;
    for(int i=n-2;i>=0;i--)
    {
        if(i==0)
        {
        	a[0]=1;
            p=0;
            break;
        }
        a[i]=query(0,i);
        if(a[i]==0)
        {
            p=i+1;
            break;
        }
    }
    for(int i=p;i;i--)
    {
        b[i]=query(i,n-1);
    }
    vector<pi> to;
    b[0]=n;
    for(int i=p;i;i--)
    {
        if(b[i]!=b[i-1]) to.push_back(mk(b[i],i-1));
    }
    a[n-1]=n;
    for(int i=p;i<n-1;i++)
    {
        if(a[i]!=a[i+1]) to.push_back(mk(a[i],i+1));
    }
    sort(to.begin(),to.end());
    int l=p,r=p;
    top=0;
    vector<int> ans;
    ans.resize(n);
    ans[p]=0;
    int lst=0;
    for(pi v:to)
    {
        vis[v.fi]=1;
    //    cout<<v.fi<<' '<<v.se<<' '<<l<<' '<<r<<endl;
        if(v.se<l)
        {
            while(l>v.se) s[++top]=--l;
            ans[s[top--]]=v.fi;
        }
        else
        {
            while(r<v.se) s[++top]=++r;
            ans[s[top--]]=v.fi;
        }
        //lst=v.fi;
        // cout<<":"<<endl;
        // for(int i=0;i<n;i++)
        //     cout<<ans[i]<<' ';
        // cout<<endl;
    }
    int pos=0;
    for(int i=1;i<n;i++)
    {
        if(!vis[i]) ans[s[++pos]]=i;
    }
   // cout<<top<<' '<<s[top]<<' '<<lst<<endl;
    //while(lst<n-1) ans[s[top--]]=++lst;
     //cout<<":"<<p<<endl;
    // for(int i=0;i<n;i++) cout<<a[i]<<' ';
    // cout<<endl;
    // for(int i=0;i<n;i++) cout<<b[i]<<' ';
    // cout<<endl;
    // for(int i=0;i<n;i++)
    //     cout<<ans[i]<<' ';
    // cout<<endl;
    return ans;
}
