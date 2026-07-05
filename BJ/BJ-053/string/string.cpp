#include<bits/stdc++.h>
using namespace std;
int n,k;
string s,t;
int dp[2010][55]; pair<int,int> lst[2010][55];
bool dp2[2010][2010][2][2];
struct Str { int a,b,c,d; } lst2[2010][2010][2][2];
int main()
{
    //system("diff string2.out string2.ans");return 0;
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int testid,tt; cin>>testid>>tt; while(tt--)
    {
        cin>>n>>k>>s; s=' '+s;
        if(1<=testid && testid<=3)
        {
            bool ok=0;
            for(int len=n; len<=15 && !ok; ++len)
            {
                for(int i=0; i<(1<<len); ++i)
                {
                    t=" ";
                    for(int j=1; j<=len; ++j) t+=(i>>j-1&1)+'0';
                    bool flag=0;
                    for(int j=1; j<=len-n+1; ++j) flag|=(t.substr(j,n)==s.substr(1,n));
                    if(!flag) continue;
                    int cnt=0;
                    for(int j=1; j<=len; ++j)
                    {
                        for(int k=j; k<=len; ++k)
                        {
                            if(k-j+1>n || t[k]>s[k-j+1]) break;
                            if(t[k]<s[k-j+1]) { cnt+=len-k+1; break; }
                            if(k-j+1!=n) ++cnt;
                        }
                    }
                    if(cnt==k)
                    {
                        cout<<t.substr(1,len)<<'\n';
                        ok=1; break;
                    }
                }
            }
            if(!ok) cout<<"Impossible\n";
            continue;
        }
        bool all0=1;
        for(int i=1; i<=n; ++i) all0&=(s[i]=='0');
        if(all0)
        {
            if(n*(n+1)/2-1>k || n==1) { cout<<"Impossible\n"; continue; }
            memset(dp,0x3f,sizeof(dp));
            dp[n*(n+1)/2-1][n]=n;
            for(int i=n*(n+1)/2-1; i<=k; ++i)
            {
                for(int j=n; j>=0; --j)
                {
                    int gti=i+min(j+1,n-1),gtj=min(j+1,n);
                    if(gti<=k && dp[gti][gtj]>dp[i][j]+1)
                    {
                        dp[gti][gtj]=dp[i][j]+1,lst[gti][gtj]={i,j};
                    }
                    gti=i,gtj=0;
                    if(dp[gti][gtj]>dp[i][j]+1)
                    {
                        dp[gti][gtj]=dp[i][j]+1,lst[gti][gtj]={i,j};
                    }
                }
            }
            int in=1e9,wz;
            for(int i=0; i<=n; ++i)
            {
                if(in>dp[k][i]) in=dp[k][i],wz=i;
            }
            if(in>=1e9) { cout<<"Impossible\n"; continue; }
            int nowi=k,nowj=wz; stack<int> ans;
            while(nowi!=n*(n+1)/2-1 || nowj!=n)
            {
                ans.push(lst[nowi][nowj].first==nowi);
                pair<int,int> tmp=lst[nowi][nowj];
                nowi=tmp.first,nowj=tmp.second;
            }
            for(int i=1; i<=n; ++i) cout<<0;
            while(!ans.empty()) cout<<ans.top(),ans.pop();
            cout<<'\n';
            continue;
        }
        bool all1=1;
        for(int i=1; i<=n; ++i) all1&=(s[i]=='1');
        if(all1)
        {
            memset(dp2,0,sizeof(dp2));
            dp2[0][0][0][0]=dp2[0][0][1][0]=1;
            bool ok=0;
            for(int len=0; len<=2000 && !ok; ++len)
            {
                for(int i=0; i<=k; ++i)
                {
                    for(int j=0; j<=1; ++j)
                    {
                        for(int l=0; l<=1; ++l)
                        {
                            //cout<<"dp: "<<dp2[278][0][0][1]<<'\n';
                            if(!dp2[i][len][j][l]) continue;
                            if(i==k && l==1) ok=1;
                            //if(l && len<7) cout<<"???: "<<i<<' '<<len<<' '<<j<<' '<<l<<'\n',exit(0);
                            if(j==0)
                            {
                                int gti=i;
                                for(int cnt0=1; len+cnt0<=2000; ++cnt0)
                                {
                                    gti+=cnt0+len;
                                    if(gti>k) break;
                                    if(!dp2[gti][len+cnt0][!j][l])
                                    {
                                        dp2[gti][len+cnt0][!j][l]=1;
                                        lst2[gti][len+cnt0][!j][l]={i,len,j,l};
                                    }
                                }
                            }
                            else
                            {
                                int gti=i;
                                for(int cnt1=1; len+cnt1<=2000; ++cnt1)
                                {
                                    gti+=(cnt1<=n-1?len+cnt1:n-1);
                                    if(gti>k) break;
                                    if(!dp2[gti][len+cnt1][!j][l || cnt1>=n])
                                    {
                                        dp2[gti][len+cnt1][!j][l || cnt1>=n]=1;
                                        lst2[gti][len+cnt1][!j][l || cnt1>=n]={i,len,j,l};
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int in=1e9; Str wz;
            for(int i=n; i<=2000; ++i)
            {
                if(dp2[k][i][0][1]) { in=i,wz={k,i,0,1}; break; }
                if(dp2[k][i][1][1]) { in=i,wz={k,i,1,1}; break; }
            }
            if(in==1e9) { cout<<"Impossible\n"; continue; }
            while(1)
            {
                if(wz.b==0) break;
                Str gt=lst2[wz.a][wz.b][wz.c][wz.d];
                for(int i=1; i<=wz.b-gt.b; ++i) cout<<!(wz.c);
                wz=gt;
            }
            cout<<'\n';
        }
    }
    return 0;
}
