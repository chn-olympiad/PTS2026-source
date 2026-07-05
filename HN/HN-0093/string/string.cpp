#include<bits/stdc++.h>
#define int long long
#define N 1000005
using namespace std;
int n,m;
string s,t;
string get(int x){
    string res;
    while(x/2) res+=to_string(x%2),x/=2;
    res+=to_string(x);
    // cout<<x<<" "<<res<<"\n";
    return res;
}
int help(string t){
    int cnt=0;
    vector<string> tt;
    for(int st=0;st<t.size();st++){
        string nt;
        for(int ed=st;ed<t.size();ed++){
            nt+=t[ed];
            if(nt<s) cnt++,tt.push_back(nt);
        }
    }
    // for(auto x:tt) cout<<x<<"\n";
    return cnt;
}
int zero(int n,int m){
    m--;
    if(m<0) return 100000000000ll;
    return m*(n-m)+(1+m)*m/2;
}
bool fl;
string res;
void dfs2(int u,int lim,int m){
    if(m==0){
        fl=1; res="";
        return ;
    }
    if(fl) return ;
    // cout<<u<<" "<<lim<<"\n";
    if(u==lim+1){
        // cout<<"OK"<<endl;
        // cout<<ht<<" "<<t<<"\n";
        int cnt=0;
        for(int st=0;st<t.size();st++){
            string nt;
            for(int ed=st;ed<t.size();ed++){
                nt+=t[ed];
                if(nt<s) cnt++;
                if(cnt>m) break;
            }
            if(cnt>m) break;
        }
        if(cnt==m){
            fl=1;
            if(res.size()) res=min(res,t);
            else res=t;
            return ;
        }
        return ;
    }
    t+="0";
    dfs2(u+1,lim,m);
    if(fl) return ;
    t.pop_back();
    t+="1";
    dfs2(u+1,lim,m);
    if(fl) return ;
    t.pop_back();
}
void dfs(int u,int lim,int m){
    if(fl) return ;
    // cout<<u<<" "<<lim<<"\n";
    if(u==lim+1){
        // cout<<"OK"<<endl;
        // cout<<ht<<" "<<t<<"\n";
        if(t.find(s)==-1) return ;
        int cnt=0;
        for(int st=0;st<t.size();st++){
            string nt;
            for(int ed=st;ed<t.size();ed++){
                nt+=t[ed];
                if(nt<s) cnt++;
                if(cnt>m) break;
            }
            if(cnt>m) break;
        }
        if(cnt==m){
            fl=1; res=t;
            return ;
        }
        return ;
    }
    t+="0";
    dfs(u+1,lim,m);
    if(fl) return ;
    t.pop_back();
    t+="1";
    dfs(u+1,lim,m);
    if(fl) return ;
    t.pop_back();
}
string getz(int x){
    string tt;
    for(int i=1;i<=x;i++) tt+="0";
    return tt;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        cin>>n>>m>>s;
        // help("010000");
        if(c<=3){
            fl=0; t="";
            for(int i=n;i<=15;i++){
                dfs(1,i,m);
                if(fl){
                    cout<<res<<"\n";
                    goto OK;
                }
            }
            cout<<"Impossible\n";
            // assert(0);
            OK:;
        }
        else if(c<=6){
            if(zero(n,n)>m){
                cout<<"Impossible\n";
                continue;
            }
            int pos=0;
            vector<int> p;
            for(int i=n;i;i++){
                if(zero(i,n)>m){
                    pos=i-1;
                    break; 
                }
            }
            for(int i=pos;i>=1;i--) if(zero(i,n)>=m-15) p.push_back(i);
            string nres;
            for(auto x:p){
                int l=m-zero(x,n);
                // cout<<x<<" "<<l<<"\n";
                fl=0; int i; res=""; t="";
                for(i=1;i<=15;i++){
                    dfs2(1,i,l);
                    // cout<<res<<"\n";
                    if(fl){
                        string tttt=getz(x)+(res.size()>=1?"1":"")+res;
                        if(!nres.size()) nres=tttt;
                        else if(tttt.size()<nres.size()) nres=tttt;
                        break;
                    }
                }
                // cout<<i<<" "<<res<<"\n";
            }
            cout<<nres<<"\n";
        }
        else{
            int res=2e18;
            int pi=0,pj=0,pk=0;
            for(int k=n;k<=100;k++){
                if(k>=res) break;
                for(int i=0;i<=100;i++){
                    if(i+k>=res) break;
                    for(int j=0;j<=100;j++){
                        if(i+j+k>=res) break;
                        if((1+i+j+k)*(i+j+k)/2-j-1==m){
                            if(i+j+k<res) res=i+j+k,pi=i,pj=j,pk=k;
                        }
                    }
                }
            }
            if(res>1e18){
                cout<<"Impossible\n";
            }
            else{
                string tt;
                for(int i=1;i<=pi;i++) cout<<0,tt+="0";
                for(int i=1;i<=pk;i++) cout<<1,tt+="1";
                for(int i=1;i<=pj;i++) cout<<0,tt+="0";
                cout<<"\n";
                // cout<<help(tt)<<"\n";
                // cout<<pi<<" "<<pk<<" "<<pj<<" "<<res<<" "<<(1+pi+pj+pk)*(pi+pj+pk)/2-pj-1<<"\n";
            }
        }
    }
}