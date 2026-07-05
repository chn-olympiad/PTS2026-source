#include<bits/stdc++.h>
using namespace std;
int cid,T;
int n,K,dep[100010],fail[100010],to[100010][2];string s;
unordered_map<int,pair<int,int>>mp;
int id(int i,int j,int k,int op){
    return i*(K+1)*(K+1)*2+j*(K+1)*2+k*2+op;
}

int calc(int i,int j,int k,int op){
    if(j>K)return 1e9;
    if(j==K&&op)return 0;
    int qwq=id(i,j,k,op);
    if(mp.count(qwq))return mp[qwq].first;
    int res=1e9,e=0;    
    for(int c=0;c<2;c++){
        if(c==0){
            int ti=to[i][0],tj=j+k+dep[i]+1,tk=k+dep[i]+1-dep[ti],top=op;
            if(i==n)tj--,tk--;
            if(ti==n)tj--,top=1;
            if(i!=ti||j!=tj||k!=tk||op!=top){
                int v=calc(ti,tj,tk,top);
                if(res>v)
                    res=v,e=c;
            }
        }else{
            int ti=to[i][1],tj=j+k+dep[ti],tk=k,top=op;
            if(ti==n)tj--,top=1;
            if(i!=ti||j!=tj||k!=tk||op!=top){
                int v=calc(ti,tj,tk,top);
                if(res>v)
                    res=v,e=c;
            }
        }
    }
    //cerr<<"^ "<<i<<' '<<j<<' '<<k<<' '<<op<<' '<<res<<'\n'; 
    mp[qwq]={res+1,e};
    return res+1;
}
void findc(int i,int j,int k,int op){
    if(j==K&&op)return;
    int qwq=id(i,j,k,op);
    int c=mp[qwq].second;
    cout<<c;
    //cerr<<"* "<<i<<' '<<j<<' '<<k<<' '<<op<<' '<<c<<' '<<s[i+1]<<' '<<dep[i]<<'\n';
    if(c==0){
        int ti=to[i][0],tj=j+k+dep[i]+1,tk=k+dep[i]+1-dep[ti],top=op;
        if(i==n)tj--,tk--;
        if(ti==n)tj--,top=1;
        findc(ti,tj,tk,top);
    }else{
        int ti=to[i][1],tj=j+k+dep[ti],tk=k,top=op;
        if(ti==n)tj--,top=1;
        findc(ti,tj,tk,top);
    }
}
void solve(){
    mp.clear();
    cin>>n>>K>>s;s=' '+s;
    if(n==1&&K&&s[1]=='0'){
        cout<<"Impossible"<<'\n';
        return;
    }
    dep[1]=1,fail[1]=0,fail[0]=-1;
    for(int i=2,j=0;i<=n;i++){
        while(j!=-1&&s[j+1]!=s[i])j=fail[j];
        fail[i]=++j;
        dep[i]=dep[fail[i]]+1;
    }
    for(int i=0;i<=n;i++){
        to[i][0]=to[i][1]=0;
        if(fail[i]!=-1)
            to[i][0]=to[fail[i]][0],
            to[i][1]=to[fail[i]][1];
        if(i!=n)
            to[i][s[i+1]-'0']=i+1;
        //cerr<<"! "<<i<<' '<<to[i][0]<<' '<<to[i][1]<<'\n';
    }
    int res=calc(0,0,0,0);
    if(res>5e8)cout<<"Impossible"<<'\n';
    else{
        findc(0,0,0,0);
        cout<<'\n';
    }
    //cerr<<'\n';
}
int main(){
    //freopen("a.err","w",stderr);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    for(cin>>cid>>T;T;T--)solve();
    return 0;
}