#include<bits/stdc++.h>
using namespace std;
#define ll long long
int n,k;
int a[205];
int tmp[205];
void brute(){
    int S=0;
    for(int i=1;i<=n;i++) S=S*2+a[i];
    for(int len=n;len<=15;len++){
        for(int t=0;t<(1<<len);t++){
            for(int i=0;i<len;i++){
                if(t&(1<<i)) tmp[i]=1;
                else tmp[i]=0;
            }
            int fl=0,xcnt=0;
            for(int i=0;i<len;i++){
                int x=0;
                for(int j=i;j<len;j++){
                    x=x*2+tmp[j];
                    if(x==S&&j-i+1==n) fl=1;
                    int w=0;
                    for(int k=i;k<=j;k++){
                        if(a[k-i+1]>tmp[k]){
                            w=1;
                            break;
                        }else if(a[k-i+1]<tmp[k]){
                            w=-1;
                            break;
                        }
                    }
                    if(w==0&&j-i+1<n) w=1;
                    if(w==1) xcnt++;
                }
            }
            if(fl&&xcnt==k){
                for(int i=0;i<len;i++) cout<<tmp[i];
                cout<<"\n";
                return;
            }
        }
    }
    cout<<"Impossible\n";
}
bool f[2][52][2005][2];
short pre[2005][52][2005][2];
inline int addw(int x,int len){
    return min(x+1,len);
}
const int B=30000;
void solve0(){
    int mn=n*(n+1)/2-1;
    if(k<mn){
        cout<<"Impossible\n";
        return;
    }
    memset(f,0,sizeof(f));
    f[1][1][1][0]=1;
    f[1][0][0][0]=1;
    int stai=0,staj=0,stak=0,staf=0;
    for(int i=2;i<=2000;i++){
        int now=!(i&1),nxt=i&1;
        memset(f[nxt],0,sizeof(f[nxt]));
        // cerr<<i<<"\n";
        for(int j=0;j<=i&&j<=n;j++){
            for(int x=0;x<=k;x++){
                int addval=addw(j,n-1),addj=min(j+1,n),addo=(j+1>=n);
                for(int o=0;o<=1;o++){
                    // if(i==8&&j==n){
                    //     cerr<<"qwq "<<x<<" "<<o<<"\n";
                    // }
                    if(!f[now][j][x][o]) continue;
                    if(!f[nxt][0][x][o]) f[nxt][0][x][o]=1,pre[i][0][x][o]=j+o*B;
                    if(x+addval<=k&&!f[nxt][addj][x+addval][o|addo]){
                        f[nxt][addj][x+addval][o|addo]=1;
                        pre[i][addj][x+addval][o|addo]=j+o*B;
                    }
                }
            }
        }
        // if(i==8) cerr<<"qwq "<<f[nxt][n][33][1]<<"\n";
        for(int j=0;j<=i&&j<=n;j++){
            if(f[nxt][j][k][1]){
                stai=i,staj=j,stak=k,staf=1;
                break;
            }
        }
        if(stai) break;
    }
    if(!stai){
        cout<<"Impossible\n";
        return;
    }
    stack<int> ans;
    while(stai){
        int prej=pre[stai][staj][stak][staf]%B;
        int wf=pre[stai][staj][stak][staf]/B;
        if(staj==0) ans.push(1);
        else ans.push(0);
        if(staj!=0) stak-=addw(staj-1,n-1);
        staj=prej;
        staf=wf;
        stai--;
    }
    while(!ans.empty()){
        cout<<ans.top();
        ans.pop();
    }
    cout<<"\n";
}
void solve(){
    cin>>n>>k;
    string s;
    cin>>s;
    int b0=0,b1=0;
    for(int i=1;i<=n;i++){
        a[i]=s[i-1]-'0';
        if(a[i]) b1=1;
        else b0=1;
    }
    if(n==1&&a[1]==0){
        if(k==0) cout<<"0\n";
        else cout<<"Impossible\n";
        return;
    }
    if(!b1){
        //all 0
        solve0();
        return;
    }
    // if(!b0){
    //     //all 1
    //     solve1();
    //     return;
    // }
    brute();
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--) solve();
    return 0;
}