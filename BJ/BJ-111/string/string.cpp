#include <iostream>
#include <cstdlib>
#include <stack>
#include <bitset>
using namespace std;

const int N=205,K=5005;

int n,k;
bool s[N];
bitset<K> f[K][2];

bool ct[N],t[N];
int clen;
void dfs(int u){
    if(u>clen) return ;
    int cans=0;
    bool appeared=false;
    --u;
    for(int i=1;i<=u;++i){
        int r=i;
        while(r<=u && r-i+1<=n && ct[r]==s[r-i+1]){
            if(r-i+1<n) ++cans;
            ++r;
        }if(r-i+1<=n && ct[r]<s[r-i+1]){
            cans+=u-r+1;
        }if(r-i+1>n) appeared=true;
    }
    /*if(u<=3){
        cout<<"----> "<<u<<' '<<cans<<' '<<appeared<<'\n';
        for(int i=1;i<=u;++i) cout<<ct[i]<<' ';
        cout<<'\n';
    }*/
    if(cans==k && appeared){
        clen=u;
        for(int i=1;i<=u;++i){
            t[i]=ct[i];
        }return ;
    }
    ++u;
    ct[u]=0;dfs(u+1);
    ct[u]=1;dfs(u+1);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    //freopen("string/string2.in","r",stdin);
    //freopen("string/string2.out","w",stdout);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    int c,T;
    cin>>c>>T;
    while(T--){
        cin>>n>>k;
        for(int i=1;i<=n;++i){
            char c;
            cin>>c;
            s[i]=c-'0';
        }
        if(c<=3){
            clen=16;
            dfs(1);
            if(clen==16){
                cout<<"Impossible\n";
            }else{
                for(int i=1;i<=clen;++i){
                    cout<<t[i];
                }cout<<'\n';
            }
        }else if(4<=c && c<=6){
            for(int i=0;i<=k*2;++i){
                f[i][0]=f[i][1]=bitset<K>();
            }f[0][0][0]=1;
            bool flag=false;
            for(int i=1;i<=k*2;++i){
                int cans=0;
                for(int j=i-2;j>=0;--j){
                    cans+=min(i-j-1,n-1);
                    //cout<<j<<' '<<i<<' '<<cans<<'\n';
                    if(cans>k) break;
                    f[i][0]|=(f[j][0]<<cans);
                    f[i][1]|=(f[j][1]<<cans);
                    if(i-j-1>=n) f[i][1]|=(f[j][0]<<cans);
                }if(f[i][1][k]){
                    stack<int> stk;
                    int u=i,ck=k,cp=1;
                    flag=true;
                    while(u>0){
                        bitset<K> cf;
                        int cans=0;
                        int _u=u;
                        for(int j=u-2;j>=0;--j){
                            cans+=min(u-j-1,n-1);
                            if(cans>k) break;
                            if(cp==1){
                                cf|=(f[j][1]<<cans);
                                if(cf[ck]){
                                    u=j;ck-=cans;cp=1;
                                    break;
                                }
                                if(u-j-1>=n) cf|=(f[j][0]<<cans);
                                if(cf[ck]){
                                    u=j;ck-=cans;cp=0;
                                    break;
                                }
                            }else{
                                cf|=(f[j][0]<<cans);
                                if(cf[ck]){
                                    u=j;ck-=cans;cp=0;
                                    break;
                                }
                            }
                        }for(int i=1;i<=_u-u-1;++i) stk.push(0);
                        stk.push(1);
                    }stk.pop();
                    while(!stk.empty()){
                        cout<<stk.top();
                        stk.pop();
                    }cout<<'\n';
                    break;
                }
            }if(!flag){
                cout<<"Impossible\n";
            }
        }else{
            cout<<"Impossible\n";
        }
    }
    return 0;
}
