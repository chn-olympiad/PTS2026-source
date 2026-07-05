#include<bits/stdc++.h>
using namespace std;
int c;
int n;
int m;
int w[2010][2010];
vector<int>to[2010];
void zm(int now)
{
    int i=0;
    if(to[now][i]==0)
    {
        w[now][i]=1;
        return;
    }
    while(to[now][i]!=0)
    {
        zm(i);
        int j=0;
        while(w[i][j]!=0)
        {
            w[now][i]+=w[i][j];
            j++;
        }
        i++;
    }
}
int cmp(int a,int b)
{
    return a>b;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
    }
    cin>>m;
    for(int i=1;i<=m;i++)
    {
        for(int zi=0;zi<=2010;zi++)
        {
            for(int mj=zi;mj<=2010;mj++)
            {
                w[zi][mj]=0;
                w[mj][zi]=0;
            }
        }
        int s,t,oxx,oyy,r;
        cin>>s>>t>>oxx>>oyy>>r;
        zm(s);
        for(int i=1;i<=n;i++)
        {
            int j=0;
            while(w[i][j]!=0)
            {
                j++;
            }j--;
            if(j>=0)//////
            {
                int tmp[j]={0};
                for(int k=0;k<=j;k++)
                {
                    tmp[k]=w[i][k];
                }
                sort(tmp,tmp+j,cmp);
                for(int k=0;k<=j;k++)
                {
                    w[i][k]=tmp[k];
                }
            }
        }
        int ans=1;
        int l=0;
        while(w[t][l]!=0)l++;
        l--;
        for(int z=1;z<=n;z++)
        {
            int ll=0;
            while(w[t][ll]!=0)ll++;
            ll--;
            bool ok=0;
            for(int p=0;p<=min(l,ll);p++)
            {
                if(w[t][p]>w[z][p])
                {
                    ans++;
                    ok=1;
                    break;
                }
                else if(w[t][p]<w[z][p])
                {
                    ok=1;
                    break;
                }
            }
            if(ok!=1)
            {
                if(l>ll)ans++;
            }
        }
        if(ans<=r)cout<<1;
        else cout<<0;
        cout<<'\n';
    }
    return 0;
}
//vimjwoxihwni
//zobuiulk
//tvyile