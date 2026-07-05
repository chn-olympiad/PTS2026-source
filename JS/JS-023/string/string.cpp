#include<bits/stdc++.h>
#define pr pair
#define f first
#define s second
#define ll long long
#define mp make_pair
#define pii pr<int,int>
#define piii pr<int,pii>
using namespace std;
int gt[202][2];
int ok[202][2];
int ob[202][2];
int fc[202][2];
int ev[202];
string s;
bitset<3008> dp[3103][202][2];
void sl()
{
    int n,m;
    cin>>n>>m>>s;
    for(int i=0;i<=n;i++)
    {
        ok[i][0]=0;
        ob[i][0]=0;
        fc[i][0]=0;
        ok[i][1]=0;
        ob[i][1]=0;
        fc[i][1]=0;
        ev[i]=0;
        if(i<n&&s[i]=='0') gt[i][0]=i+1;
        else
        {
            if(i<n) ok[i][0]++;
            else fc[i][0]+=n-1;
            string t=s.substr(0,i);
            t.push_back('0');
            for(int j=i;j>=0;j--)
            {
                bool eq=1;
                bool sm=0;
                int fw=-1;
                for(int k=0;k<j;k++) if(s[k]!=t[i+1-j+k])
                {
                    fw=k;
                    eq=0;
                    sm=s[k]>t[i+1-j+k];
                    break;
                }
                if(eq)
                {
                    gt[i][0]=j;
                    break;
                }
                else
                {
                    if(sm) ok[i][0]++,ob[i][0]+=i+1-j;
                    else fc[i][0]+=fw;
                }
            }
        }
        if(i<n&&s[i]=='1') gt[i][1]=i+1;
        else
        {
            fc[i][1]=min(i,n-1);
            string t=s.substr(0,i);
            t.push_back('1');
            for(int j=i;j>=0;j--)
            {
                bool eq=1;
                bool sm=0;
                int fw=-1;
                for(int k=0;k<j;k++) if(s[k]!=t[i+1-j+k])
                {
                    fw=k;
                    eq=0;
                    sm=s[k]>t[i+1-j+k];
                    break;
                }
//                cout<<"F "<<i<<' '<<j<<' '<<eq<<sm<<endl;
                if(eq)
                {
                    gt[i][1]=j;
                    break;
                }
                else
                {
                    if(sm) ok[i][1]++,ob[i][1]+=i+1-j;
                    else fc[i][1]+=fw;
                }
            }
        }
        ev[i]=0;
        for(int j=1;j<=i;j++)
        {
            bool eq=1;
            bool sm=0;
            int fw=-1;
            for(int k=0;k<j;k++) if(s[k]!=s[i-j+k])
            {
                fw=k;
                eq=0;
                sm=s[k]>s[i-j+k];
                break;
            }
            if(sm||eq) ev[i]+=j;
            else ev[i]+=fw;
        }
        if(i==n) ev[i]--;
    }
    int ml=min(3100,300*200/n);
    for(int i=0;i<=n;i++)
    {
        dp[0][i][1]=0;
        dp[0][i][1][ev[i]]=1;
    }
    int fa=-1;
    for(int i=1;i<=ml;i++)
    {
        for(int j=0;j<=n;j++)
        {
            dp[i][j][0]=0;
            dp[i][j][1]=0;
            for(int k=0;k<2;k++)
            {
                int gv=fc[j][k]+ok[j][k]*(i+j)-ob[j][k];
                if(gv>m) continue;
                int to=gt[j][k];
                dp[i][j][0]|=dp[i-1][to][to==n]<<gv;
                dp[i][j][1]|=dp[i-1][to][1]<<gv;
            }
        }
        if(dp[i][0][0][m]==1)
        {
            fa=i;
            break;
        }
    }
    if(fa==-1)
    {
        cout<<"Impossible\n";
        return;
    }
//    cout<<"Fa "<<' '<<fa<<endl;
    int cv=m,cj=0;
    bool ch=0;
    string ans;
    while(fa)
    {
        bool fd=0;
//        cout<<"O "<<fa<<' '<<cj<<' '<<ch<<' '<<cv<<endl;
        for(int k=0;k<2;k++)
        {
            int gv=fc[cj][k]+ok[cj][k]*(fa+cj)-ob[cj][k];
            if(gv>cv) continue;
            int to=gt[cj][k];
            if(dp[fa-1][to][ch||to==n][cv-gv])
            {
                fd=1;
                fa--;
                cj=to;
                ch|=to==n;
                cv-=gv;
                ans.push_back('0'+k);
                break;
            }
        }
        assert(fd);
    }
    cout<<ans<<endl;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios_base::sync_with_stdio(0);
    int c,t;
    cin>>c>>t;
    while(t--) sl();
    return 0;
}/*0 1
4 0
1100
*/
