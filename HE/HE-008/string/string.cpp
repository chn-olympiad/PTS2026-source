#include<bits/stdc++.h>
using namespace std;
using ull=unsigned long long;
const int N=205;
const int L=155;
const int M=2005;
int cid;
int T;
int n,k;
int s[N];
class SOL{
public:
    bool f[M][2][2][2][M];
    vector<int> ve;
    void dfs(int len,int op0,int op1,int op2,int k){
        if(len==0)return;
        if(op2){
            if(f[len-1][op0][0][0][k]){
                dfs(len-1,op0,0,0,k);
            }
            else{
                dfs(len-1,op0,1,0,k);
            }
            ve.push_back(1);
            return;
        }
        if(op1&&k>=n-1&&f[len-1][op0][op1][0][k-(n-1)]){
            dfs(len-1,op0,op1,0,k-(n-1));
            ve.push_back(0);
            return;
        }
        if(op1){
            for(int tp0:{0,1}){
                for(int tp1:{0,1}){
                    if(f[len-n][tp0][tp1][1][k-(n*(n+1)/2-1)]){
                        dfs(len-n,tp0,tp1,1,k-(n*(n+1)/2-1));
                        int cn=n;
                        while(cn--)ve.push_back(0);
                        return;
                    }
                }
            }
            return;
        }
        for(int nl=1;nl<n;++nl){
            if(nl*(nl+1)/2>k)break;
            if(f[len-nl][op0][0][1][k-nl*(nl+1)/2]){
                dfs(len-nl,op0,0,1,k-nl*(nl+1)/2);
                int cn=nl;
                while(cn--)ve.push_back(0);
                return;
            }
        }
    }
    void prt(){
        for(int val:ve)cout<<val;
        cout<<'\n';
    }
    void sol(){
        if(n==1){
            cout<<"Impossible\n";
            return;
        }
        if(n*(n+1)/2-1>k){
            cout<<"Impossible\n";
            return;
        }
        memset(f,0,sizeof(f));
        f[0][0][0][1][0]=1;
        ve.clear();
        for(int i=0;i<M;++i){
            if(f[i][1][0][0][k]){
                dfs(i,1,0,0,k);
                prt();
                break;
            }
            if(f[i][1][1][0][k]){
                dfs(i,1,1,0,k);
                prt();
                break;
            }
            for(int op0:{0,1}){
                for(int j=0;j<k;++j){
                    f[i+1][op0][0][1][j]|=f[i][op0][0][0][j]|f[i][op0][1][0][j];
                    if(j+n-1<=k){
                        f[i+1][1][1][0][j+n-1]|=f[i][1][1][0][j];
                    }
                    if(j+n*(n+1)/2-1<=k){
                        f[i+n][1][1][0][j+n*(n+1)/2-1]|=f[i][op0][0][1][j];
                    }
                    for(int nl=1;nl<n;++nl){
                        if(j+nl*(nl+1)/2>k)break;
                        f[i+nl][op0][0][0][j+nl*(nl+1)/2]|=f[i][op0][0][1][j];
                    }
                }
            }
        }
    }
}sol_q0;
bool ch(){
    int cn=n-1;
    for(int i=2;i<=n;++i){
        int j=1;
        while(i+j-1<=n&&s[i+j-1]==s[j])++j;
        cn+=j-1;
        if(i+j-1<=n&&s[i+j-1]<s[j]){
            cn+=n-(i+j-1)+1;
        }
    }
    return cn>k;
}
class SOLBL{
public:
    void sol(){
        for(int len=n;len<=15;++len){
            vector<int> ve(len);
            bool fl=0;
            for(int z=0;z<(1<<len);++z){
                for(int i=0;i<len;++i){
                    if(z&(1<<i))ve[i]=1;
                    else ve[i]=0;
                }
                bool lf=0;
                int cn=0;
                for(int i=0;i<len;++i){
                    bool nf=0;
                    for(int j=i;j<len;++j){
                        if(nf){
                            ++cn;
                            continue;
                        }
                        if(ve[j]==s[j-i+1]){
                            if(j-i+1==n){
                                lf=1;
                                break;
                            }
                            ++cn;
                            continue;
                        }
                        if(ve[j]>s[j-i+1])break;
                        nf=1;
                        ++cn;
                    }
                }
                if(lf&&cn==k){
                    fl=1;
                    break;
                }
            }
            if(fl){
                for(int val:ve){
                    cout<<val;
                }
                cout<<'\n';
                return;
            }
        }
    }
}sol_bl;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>cid;
    cin>>T;
    while(T--){
        cin>>n>>k;
        bool fl=0;
        for(int i=1;i<=n;++i){
            char c;
            cin>>c;
            s[i]=c-'0';
            fl|=s[i];
        }
        if(!fl){
            sol_q0.sol();
            continue;
        }
        if(ch()){
            cout<<"Impossible\n";
            continue;
        }
        if(cid<=3){
            sol_bl.sol();
            continue;
        }
    }
    return 0;
}
/*
g++ -o string string.cpp -O2 -std=c++14 && time ./string
*/