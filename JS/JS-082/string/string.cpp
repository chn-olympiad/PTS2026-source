#include<bits/stdc++.h>
using namespace std;
#define ll long long
string st;
int c,t,n,k,dp[3010],fr[3010],ans[3010];
queue<string> q;

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    cin>>c>>t;
    while(t--){
        cin>>n>>k>>st;
        if(c<=3){
            unordered_map<string,bool> h;
            bool pd=1;
            while(!q.empty())q.pop();
            q.push(st);
            while(!q.empty())
            {
                string f=q.front();
                q.pop();
                int sum=0;
                for(int i=0;i<f.size();i++)
                {
                    string ss="";
                    for(int j=i;j<f.size();j++)
                    {
                        ss=ss+f[j];
                        if(ss<st)sum++;
                        if(ss>st)break;
                    }
                }
                if(sum==k){
                    pd=0;
                    cout<<f<<'\n';
                    break;
                }if(sum<k&&f.size()<15){
                    if(!h["0"+f])q.push("0"+f),h["0"+f]=1;
                    if(!h["1"+f])q.push("1"+f),h["1"+f]=1;
                    if(!h[f+"0"])q.push(f+"0"),h[f+"0"]=1;
                    if(!h[f+"1"])q.push(f+"1"),h[f+"1"]=1;

                }
            }
            if(pd)cout<<"Impossible\n";
            continue;
        }
        if(c>=4&&c<=6){
            if(n==1){
                if(!k)cout<<"0\n";
                  else cout<<"Impossible\n";
            }else{
                memset(dp,0x3f,sizeof(dp));
                memset(fr,0,sizeof(fr));
                if(k<n*(n+1)/2-1){cout<<"Impossible\n";continue;}
                for(int j=n;(j*2-n+2)*(n-1)/2<=k;j++)
                  dp[(j*2-n+2)*(n-1)/2]=j;
                for(int i=n*(n+1)/2;i<=k;i++)
                {
                    for(int j=1;j<=n-1;j++)
                    if(i-j*(j+1)/2>0){
                        if(dp[i]>dp[i-j*(j+1)/2]+j+1)
                        {
                            dp[i]=dp[i-j*(j+1)/2]+j+1;
                            fr[i]=i-j*(j+1)/2;
                        }
                    }else break;
                    for(int j=n;(i-(j*2-n+2)*(n-1)/2)>0;j++)
                        if(dp[i]>dp[i-(j*2-n+2)*(n-1)/2]+j+1){
                            dp[i]=dp[i-(j*2-n+2)*(n-1)/2]+j+1;
                            fr[i]=i-(j*2-n+2)*(n-1)/2;
                        }
                }
                if(dp[k]==0x3f3f3f3f)cout<<"Impossible\n";
                else{
                    int tot=0,cur=k;
                    while(fr[cur]){
                        tot++;
                        ans[tot]=cur;
                        cur=fr[cur];
                    }
                    for(int i=1;i<=dp[ans[tot]];i++)
                        cout<<'0';
                    for(int i=tot;i>=1;i--)
                    {

                    }
                    cout<<'\n';
                }
            }
            continue;
        }
    }
    return 0;
}
