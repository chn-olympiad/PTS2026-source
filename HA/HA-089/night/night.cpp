#include<bits/stdc++.h>
#define int long long
#define N 255
#define mod 998244353
#define pii pair<int,int>
#define x first
#define y second
using namespace std;
int id,Tc=1,n,m,a[N],b[N],sa[N];
pii g[N][N][2];
bool f[N][N][2];
void solve(int cs){
    if(!cs)return;
    cin>>n>>m;
    int xa=0,xb=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        sa[i]=sa[i-1]^a[i];
        xa^=a[i];
    }
    for(int i=1;i<=m;i++){
        cin>>b[i];
        xb^=b[i];
    }
    if(xa!=xb){
        cout<<"No\n";
        return;
    }
    if(id>=1&&id<=2){
        int cur=n-m;
        for(int i=0;i<1<<cur;i++){
            deque<int>q;
            for(int j=1;j<=n;j++){
                q.push_back(a[j]);
            }
            for(int j=0;j<cur;j++){
                if(i>>j&1){//1
                    auto x=q.front();
                    q.pop_front();
                    auto y=q.front();
                    q.pop_front();
                    q.push_back(x^y);
                }
                else{//2
                    auto x=q.back();
                    q.pop_back();
                    auto y=q.back();
                    q.pop_back();
                    q.push_front(x^y);
                }
            }
            bool flag=1;
            for(int j=1;j<=m;j++){
                if(q.front()!=b[j]){
                    flag=0;
                    break;
                }
                q.pop_front();
            }
            if(flag){
                cout<<"Yes\n";
                for(int j=0;j<cur;j++){
                    if(i>>j&1)cout<<'1';
                    else cout<<'2';
                    cout<<' ';
                }
                cout<<'\n';
                return;
            }
        }
        cout<<"No\n";
        return;
    }
    else if(id==3){
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++){
            cout<<'1';
            cout<<' ';
        }
        cout<<'\n';
        return;
    }
    else if(id>=7&&id<=11){
        memset(f,0,sizeof f);
        f[0][0][0]=1;
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(f[i][j][1]){
                    for(int k=i+1;k<=n;k++){
                        if((k-i)%3!=1)continue;
                        if(k-i==1)continue;
                        if((sa[i]^sa[k])==b[j+1]){
                            f[k][j+1][1]=1;
                            g[k][j+1][1]={i,1};
                        }
                    }
                }
                if(f[i][j][0]){
                    for(int k=i+1;k<=n;k++){
                        if(k-i!=1)continue;
                        if((sa[i]^sa[k])==b[j+1]){
                            f[k][j+1][0]=1;
                            g[k][j+1][0]={i,0};
                            f[k][j+1][1]=1;
                            g[k][j+1][1]={i,0};
                        }
                    }
                }
            }
        }
        if(f[n][m][0]==0&&f[n][m][1]==0){
            cout<<"No\n";
            return;
        }
        int cz=0;
        if(f[n][m][1])cz=1;
        int du=0;
        int cx=n,cy=m;
        vector<int>res;
        while(cx!=0||cy!=0){
            int tmp=(cx-g[cx][cy][cz].x)/3;
            for(int i=1;i<=tmp;i++){
                res.push_back(2);
                res.push_back(2);
                if(i!=tmp)res.push_back(1);
                else du++;
            }
            auto it=g[cx][cy][cz];
            cx=it.x;cy--;cz=it.y;
        }
        for(int i=1;i<=du;i++){
            res.push_back(1);
        }
        cout<<"Yes\n";
        for(auto it:res){
            cout<<it<<' ';
        }
        cout<<'\n';
    }
    else if(id>=4&&id<=6){
        vector<int>res;
        for(int i=1;i<=n;i++){
            int x=i%3,y=(n-i)%3;
            if(x==0||y==0)continue;
            if(sa[i]==b[1]&&x==y){
                if(x==1){
                    for(int t=1;t<=i/3;t++){
                        res.push_back(1);
                        res.push_back(1);
                        res.push_back(2);
                    }
                    for(int t=1;t<=(n-i)/3;t++){
                        res.push_back(2);
                        res.push_back(2);
                        res.push_back(1);
                    }
                }
                else{
                    for(int t=1;t<=i/3;t++){
                        res.push_back(1);
                        res.push_back(1);
                        res.push_back(2);
                    }
                    res.push_back(1);
                    for(int t=1;t<=(n-i)/3;t++){
                        res.push_back(1);
                        res.push_back(1);
                        res.push_back(2);
                    }
                    res.push_back(1);
                }
            }
            if(sa[i]==b[2]&&x!=y){
                if(x==1){
                    for(int t=1;t<=i/3;t++){
                        res.push_back(1);
                        res.push_back(1);
                        res.push_back(2);
                    }
                    for(int t=1;t<=(n-i)/3;t++){
                        res.push_back(2);
                        res.push_back(2);
                        res.push_back(1);
                    }
                    res.push_back(2);
                }
                else{
                    for(int t=1;t<=i/3;t++){
                        res.push_back(1);
                        res.push_back(1);
                        res.push_back(2);
                    }
                    res.push_back(1);
                    for(int t=1;t<=(n-i)/3;t++){
                        res.push_back(1);
                        res.push_back(1);
                        res.push_back(2);
                    }
                }
            }
        }
        if(res.size()){
            cout<<"Yes\n";
            for(auto it:res){
                cout<<it<<' ';
            }
            cout<<'\n';
            return;
        }
        cout<<"No\n";
    }
    else{
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++){
            cout<<"1 ";
        }
        cout<<'\n';
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    // init();
    cin>>id>>Tc;
    for(int cs=1;cs<=Tc;cs++){
        solve(cs);
    }
    // cerr<<clock()*1.0/CLOCKS_PER_SEC<<'\n';
    return 0;
}