#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=255;
int id,t,n,m,a[N],qz[N],w[N],b[N],g[N],dp[N][N];
vector<int>rs;
void solve(int x,int y){
    for(int i=1;i<=x;i++){
        if((qz[x]^qz[i-1])==b[y]&&dp[i-1][y-1]&&g[x-i+1]){
            rs.push_back(x-i+1);
            solve(i-1,y-1);
            return;
        }
    }
}
vector<int>rr;
void g1(int x){
    rr.push_back(1);
    if(x==4)return;
    rr.push_back(2);
    for(int i=4;i<=x-2;i+=6){
        if((x-2-i)%6==4){
            g1(i);
            g1(x-2-i);
            return;
        }
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>id>>t;
    while(t--){
        cin>>n>>m;
        for(int i=4;i<=n;i+=6)g[i]=1;
        for(int i=7;i<=n;i+=6)g[i]=1;
        for(int i=1;i<=n;i++)cin>>a[i],qz[i]=qz[i-1]^a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        if(n-m<=16){
            int res=-1,sl=0;
            for(int i=0;i<(1<<n-m);i++){
                deque<int>q,qs;
                for(int j=1;j<=n;j++)q.push_back(a[j]),qs.push_back(1);
                for(int j=1;j<=n-m;j++){
                    if(i>>j-1&1){
                        int s1=q.back(),t1=qs.back();
                        q.pop_back();qs.pop_back();
                        int s2=q.back(),t2=qs.back();
                        q.pop_back();qs.pop_back();
                        q.push_front(s1^s2);
                        qs.push_front(t1+t2);
                    }else{
                        int s1=q.front(),t1=qs.front();
                        q.pop_front();qs.pop_front();
                        int s2=q.front(),t2=qs.front();
                        q.pop_front();qs.pop_front();
                        q.push_back(s1^s2);
                        qs.push_back(t1+t2);
                    }
                }
                int oks=1;
                for(int i=0;i<m;i++)if(q[i]!=b[i+1])oks=0;
                if(oks){
                    sl++;
                    res=i;
                    break;
                }
            }
            if(res==-1)cout<<"No\n";
            else{
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    if(res>>i-1&1)cout<<"2 ";
                    else cout<<"1 ";
                }
                cout<<"\n";
            }
        }else if(m==1){
            if(qz[n]==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<"1 ";
                cout<<"\n";
            }else cout<<"No\n";
        }else{
            memset(dp,0,sizeof(dp));
            int res=0;
            for(int i=1;i<=n;i++){
                int oks=1;
                for(int j=1;j<=i;j++){
                    oks&=a[j]==b[j];
                }
                if(oks)dp[i][i]=1;
                for(int j=1;j<=i;j++){
                    for(int k=1;k<=i;k++){
                        if((qz[i]^qz[k-1])==b[j]&&g[i-k+1]){
                            dp[i][j]|=dp[k-1][j-1];
                        }
                    }
                }
            }
            if(!dp[n][m])cout<<"No\n";
            else{
                cout<<"Yes\n";
                // for(int i=1;i<=n-m;i++)cout<<"1 ";
                // cout<<"\n";
                rs.clear();
                solve(n,m);
                rr.clear();
                for(int i=rs.size()-1;i>=0;i--){
                    if(rs[i]%6==4){
                        g1(rs[i]);
                    }else{
                        int tmp=rs[i];
                        while(tmp>7){
                            rr.push_back(1);
                            rr.push_back(2);
                            rr.push_back(1);
                            tmp-=6;
                        }
                        rr.push_back(1);
                    }
                }
                for(auto c:rs){
                    if(c%6==4){
                        for(int i=1;i<=c/2;i++)rr.push_back(2);
                    }else{
                        rr.push_back(2);
                        rr.push_back(1);
                        rr.push_back(2);
                        rr.push_back(2);
                        for(int i=1;i<=(c-5)/2;i++)rr.push_back(2);
                    }
                }
                reverse(rr.begin(),rr.end());
                for(auto c:rr)cout<<c<<" ";
                cout<<"\n";
            }
        }
    }
}