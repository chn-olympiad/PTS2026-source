#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int MAXN=260;
const ll mod=998244353;
int c,t;
int n,m,a[MAXN],b[MAXN],s[MAXN],op[MAXN],dp[MAXN][MAXN],ord[MAXN],cnt;
deque<int> q;
bool f;
void dfs(int now){
    if(now==n-m+1){
        bool ok=1;
        for(int i=1;i<=m;i++){
            if(b[i]!=q.front()){
                for(int j=i-1;j>=1;j--){
                    q.push_front(b[j]);
                }
                ok=0;
                break;
            }
            q.pop_front();
        }
        if(ok){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<op[i]<<' ';
            cout<<'\n';
            f=1;
        }
        return;
    }
    int l1=q.front();q.pop_front();
    int l2=q.front();q.pop_front();
    q.push_back(l1^l2);
    op[now]=1;
    dfs(now+1);
    if(f) return;
    q.pop_back();
    q.push_front(l2);
    q.push_front(l1);
    int r1=q.back();q.pop_back();
    int r2=q.back();q.pop_back();
    q.push_front(r1^r2);
    op[now]=2;
    dfs(now+1);
    if(f) return;
    q.pop_front();
    q.push_back(r2);
    q.push_back(r1);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    if(c<=2){
        while(t--){
            cin>>n>>m;f=0;
            for(int i=1;i<=n;i++) cin>>a[i];
            for(int j=1;j<=m;j++) cin>>b[j];
            for(int i=1;i<=n;i++) q.push_back(a[i]);
            dfs(1);
            while(q.size()) q.pop_back();
            if(!f){
                cout<<"No\n";
            }
        }
        return 0;
    }
    if(c==3){
        while(t--){
            cin>>n>>m;
            assert(m==1);
            int sum=0;
            for(int i=1;i<=n;i++) cin>>a[i],sum^=a[i];
            for(int j=1;j<=m;j++) cin>>b[j];
            if(sum==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++) cout<<1<<' ';
                cout<<'\n';
            }
            else cout<<"No\n";
        }
        return 0;
    }
    if((c>=4&&c<=6)){
        while(t--){
            cin>>n>>m;
            assert(m==2);
            for(int i=1;i<=n;i++) cin>>a[i],s[i]=s[i-1]^a[i];
            for(int j=1;j<=m;j++) cin>>b[j];
            f=0;
            for(int l=1;l<=n;l++){
                for(int r=l;r<=n;r++){
                    int pl=l-1,pr=n-r,mid=r-l+1;
                    if((s[r]^s[l-1])==b[1]){
                        if((pr-pl+3)%3==1&&mid%3==1){
                            int sl=pl,sr=pr;
                            cout<<"Yes\n";f=1;
                            while(sl>1||sr>1){
                                if(sl>1){
                                    cout<<1<<' ';
                                    sl-=2;
                                    sr+=1;
                                }
                                if(sr>1){
                                    cout<<2<<' ';
                                    sr-=2;
                                    sl+=1;
                                }
                            }
                            sl=mid,sr=0;
                            while(sl>1||sr>1){
                                if(sl>1){
                                    cout<<1<<' ';
                                    sl-=2;
                                    sr+=1;
                                }
                                if(sr>1){
                                    cout<<2<<' ';
                                    sr-=2;
                                    sl+=1;
                                }
                            }
                            cout<<'\n';
                            break;
                        }
                        if((pr-pl+3)%3==2&&mid%3==2){
                            int sl=pl,sr=pr;
                            cout<<"Yes\n";f=1;
                            while(sl>1||sr>1){
                                if(sl>1){
                                    cout<<1<<' ';
                                    sl-=2;
                                    sr+=1;
                                }
                                if(sr>1){
                                    cout<<2<<' ';
                                    sr-=2;
                                    sl+=1;
                                }
                            }
                            sl=0,sr=mid;
                            while(sl>1||sr>1){
                                if(sl>1){
                                    cout<<1<<' ';
                                    sl-=2;
                                    sr+=1;
                                }
                                if(sr>1){
                                    cout<<2<<' ';
                                    sr-=2;
                                    sl+=1;
                                }
                            }
                            cout<<'\n';
                            break;
                        }
                    }
                    if((s[r]^s[l-1])==b[2]){
                        if((pr-pl+3)%3==1&&mid%3==2){
                            int sl=pl,sr=pr;
                            cout<<"Yes\n";f=1;
                            while(sl>1||sr>1){
                                if(sl>1){
                                    cout<<1<<' ';
                                    sl-=2;
                                    sr+=1;
                                }
                                if(sr>1){
                                    cout<<2<<' ';
                                    sr-=2;
                                    sl+=1;
                                }
                            }
                            sl=mid,sr=0;
                            while(sl>1||sr>1){
                                if(sl>1){
                                    cout<<1<<' ';
                                    sl-=2;
                                    sr+=1;
                                }
                                if(sr>1){
                                    cout<<2<<' ';
                                    sr-=2;
                                    sl+=1;
                                }
                            }
                            cout<<'\n';
                            break;
                        }
                        if((pr-pl+3)%3==2&&mid%3==1){
                            int sl=pl,sr=pr;
                            cout<<"Yes\n";f=1;
                            while(sl>1||sr>1){
                                if(sl>1){
                                    cout<<1<<' ';
                                    sl-=2;
                                    sr+=1;
                                }
                                if(sr>1){
                                    cout<<2<<' ';
                                    sr-=2;
                                    sl+=1;
                                }
                            }
                            sl=0,sr=mid;
                            while(sl>1||sr>1){
                                if(sl>1){
                                    cout<<1<<' ';
                                    sl-=2;
                                    sr+=1;
                                }
                                if(sr>1){
                                    cout<<2<<' ';
                                    sr-=2;
                                    sl+=1;
                                }
                            }
                            cout<<'\n';
                            break;
                        }
                    }
                }
                if(f) break;
            }
            if(!f){
                cout<<"No\n";
            }
        }
        return 0;
    }
    if(c>=7&&c<=11){
        while(t--){
            cin>>n>>m;
            for(int i=1;i<=n;i++) cin>>a[i],s[i]=s[i-1]^a[i];
            for(int j=1;j<=m;j++) cin>>b[j];
            int poi=0;
            for(int i=1;i<=n;i++){
                if(a[i]==b[i]) poi=i;
                else break;
            }
            assert(poi>=3);
            if(poi==m){
                if((s[n]^s[poi])!=0||n-poi%3!=0){
                    cout<<"No\n";
                }
                else{
                    cout<<"Yes\n";
                    for(int i=1;i<=(n-poi)/3;i++){
                        cout<<"2 2 1 ";
                    }
                    cout<<'\n';
                }
            }
            memset(dp,0,sizeof(dp));
            dp[poi][poi]=poi;
            for(int i=poi+1;i<=m;i++){
                for(int l=poi;l<n;l++){
                    for(int r=l+4;r<=n;r+=3){
                        if(dp[i-1][l]&&(s[r]^s[l])==b[i]){
                            dp[i][r]=l;
                            break;
                        }
                    }
                }
            }
            if(dp[m][n]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++) cout<<1<<' ';
                cout<<'\n';
            }
            else{
                cout<<"No\n";
            }
        }
    }
    return 0;
}
