#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,T,n,k;
string s;
int ans[20];
int f[2010][2];
int minn[2010],pre2[2010][2010];
bool f2[2010][2010];
pair<int,int>pre[2010][2];
bool fl;
int calc(int x){
    if(x<n) return (x+1)*x/2;
    return (x+x-n+2)*(n-1)/2;
}
vector<int>v;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>T;
    // cerr<<c<<" "<<T<<'\n';
    // cerr<<c<<" "<<T<<'\n';
    while(T--){
        cin>>n>>k>>s;
        //cerr<<"asdffd\n";
        if(c<=3){
            fl=0;
            int cnt=0;
            for(int i=0;i<n;i++){
                cnt<<=1;
                cnt+=(s[i]-'0');
            }
            for(int i=n;i<=15;i++){
                for(int j=0;j<(1<<i);j++){
                    bool ok=0;
                    int num=0;
                    for(int c=0;c<i;c++){
                        int temp=(j&((1<<(c+n))-1));
                        temp>>=c;
                        if(temp==cnt) ok=1;
                        ans[c]=(j>>c&1);
                    }
                    if(ok==0) continue;
                    reverse(ans,ans+i);
                    for(int c=0;c<i;c++){
                        for(int d=c;d<min(i,c+n);d++){
                            if(ans[d]>s[d-c]-'0'){
                                break;
                            }
                            if(ans[d]<s[d-c]-'0'){
                                num+=i-d;
                                break;
                            }
                            if(d-c<n-1) num++;
                        }
                    }
                    if(num==k){
                        for(int c=0;c<i;c++) cout<<ans[c];
                        cout<<'\n';
                        fl=1;
                        break;
                    }
                }
                if(fl) break;
            }
            if(!fl){
                cout<<"Impossible\n";
            }
            continue;
        }
        if(c<=6){
            //cerr<<"aaaaa\n";
            v.clear();
            for(int i=0;i<=k;i++) f[i][0]=f[i][1]=1e9;
            f[0][0]=0;
            for(int i=1;i<=k;i++){
                int num=calc(i);
                //cerr<<i<<" "<<num<<"uuuuu\n";
                for(int j=num;j<=k;j++){
                    if(i<n){
                        if(f[j-num][0]+i+1<f[j][0]){
                            f[j][0]=f[j-num][0]+i+1;
                            pre[j][0]={j-num,0};
                        }
                    }else{
                        if(f[j-num][0]+i+1<f[j][1]){
                            f[j][1]=f[j-num][0]+i+1;
                            pre[j][1]={j-num,0};
                        }
                        if(f[j-num][1]+i+1<f[j][1]){
                            f[j][1]=f[j-num][1]+i+1;
                            pre[j][1]={j-num,1};
                        }
                    }
                    // if(f[j][0]!=1e9) cerr<<j<<" "<<0<<'\n';
                    // if(f[j][1]!=1e9) cerr<<j<<" "<<1<<'\n';
                }
            }
            if(f[k][1]==1e9){
                cout<<"Impossible\n";
                continue;
            }
            //cerr<<f[k][1]<<"kkkkk\n";
            pair<int,int>now={k,1};
            while(now.first!=0||now.second!=0){
                for(int i=1;i<f[now.first][now.second]-f[pre[now.first][now.second].first][pre[now.first][now.second].second];i++){
                    v.push_back(0);
                }
                v.push_back(1);
                now=pre[now.first][now.second];
            }
            for(int i=0;i<v.size()-1;i++){
                cout<<v[i];
            }
            cout<<'\n';
            continue;
        }
        if(c<=9){
            for(int i=0;i<=k;i++){
                for(int j=0;j<=k;j++){
                    f2[i][j]=0;
                    minn[j]=1e9;
                }
            }
            f2[1][0]=1;
            minn[0]=1;
            for(int i=2;i<=k;i++){
                for(int j=i-1;j<=k;j++){
                    int temp=j-(i-1);
                    int temp2=i-n-1;
                    if(minn[temp]<=temp2){
                        f[i][j]=1;
                        minn[j]=min(minn[j],i);
                        pre2[i][j]=minn[temp];
                        continue;
                    }
                    if(j==i-1){
                        f[i][j]=1;
                        minn[j]=min(minn[j],i);
                        pre2[i][j]=0;
                        continue;
                    }
                    if(f[i-1][temp]){
                        f[i][j]=1;
                        minn[j]=min(minn[j],i);
                        pre2[i][j]=i-1;
                    }
                }
            }
            if(minn[k]==1e9){
                cout<<"Impossible\n";
                continue;
            }
            v.clear();
            pair<int,int>now={minn[k],k};
            for(int i=1;i<n;i++) v.push_back(1);
            while(now.first!=0){
                pair<int,int>nxt;
                nxt.first=pre2[now.first][now.second];
                nxt.second=now.second-(now.first-1);
                if(nxt.first==0){
                    v.push_back(1);
                    for(int i=1;i<now.first;i++) v.push_back(0);
                    break;
                }
                if(nxt.first==now.first-1){
                    v.push_back(1);
                    now=nxt;
                    continue;
                }
                for(int i=1;i<=n;i++) v.push_back(1);
                for(int i=n+1;i<=now.first-nxt.first;i++) v.push_back(0);
                now=nxt;
            }
            for(auto i:v) cout<<i;
            cout<<'\n';
            continue;
        }
    }
}