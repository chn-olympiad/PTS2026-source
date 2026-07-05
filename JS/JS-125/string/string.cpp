#include<bits/stdc++.h>
#define pb push_back
using namespace std;
int c,t,n,k,A,B,C,ans,bns,flg,now,suc;
string s;
vector<int>g,b;
void dfs(int n,int k,int lst,int f,int p){
    if(ans==-1||flg==0)return;
    /*if(k<n){
        if(k!=0)ans=-1;
        return;
    }*/
    if(k==0)return;
    int l=((n-1)*(n-2)+2*k)/(2*(n-1));
    if(l<n-1){
        lst=min(lst,n-2);
        for(;lst;lst--){
            int cnt=lst*(lst+1)/2;
            if(cnt<=k)break;
        }
        g.pb(lst);
        bns+=lst+1;
        dfs(n,k-(lst*(lst+1)/2),lst,0,p);
    }
    else{
        if(f)l-=p;
        else flg=0;
        bns+=l+1;
        g.pb(l);
        dfs(n,k-(n-1)*l+(n-1)*(n-2)/2,l,0,p);
    }
}
void check(string buf){
    int res=0,h=0;
    string tmp;
    for(int i=0;i<buf.size();i++){
        tmp="";
        for(int j=i;j<buf.size();j++){
            tmp+=buf[j];
            if(tmp<s)res++;
            if(h!=1&&tmp==s)h=1;
        }
    }
    if(h==1&&res==k){
        suc=1;
        cout<<buf<<'\n';
    }
}
void dfs(int np,int len,string tmp){
    if(suc)return;
    if(np==len){
        check(tmp);
        return;
    }
    dfs(np+1,len,tmp+"1");
    dfs(np+1,len,tmp+"0");
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    for(int i=0;i<t;i++){
        cin>>n>>k>>s;
        B=1;C=1;if(n<=15)A=1;
        for(int j=0;j<s.size();j++){
            if(s[j]!='0')B=0;
            if(s[j]!='1')C=0;
        }
        if(B){
            if(n==1){
                cout<<"Impossible\n";
            }
            else if(n==2){
                if(k==1)cout<<"Impossible\n";
                else{
                    for(int j=0;j<k;j++)
                        cout<<0;
                    cout<<'\n';
                }
            }
            else if(((n-1)*(n-2)+2*k)/(2*(n-1))<n){
                cout<<"Impossible\n";
            }
            else if(((n-1)*(n-2)+2*k)%(2*(n-1))==0){
                for(int j=0;j<((n-1)*(n-2)+2*k)/(2*(n-1));j++)
                    cout<<0;
                cout<<'\n';
            }
            else{
                ans=0;flg=1;now=INT_MAX;
                for(int ii=0;ii<((n-1)*(n-2)+2*k)/(2*(n-1))&&flg&&ans!=-1;ii++){
                    g.clear();
                    bns=0;//now=INT_MAX;
                    dfs(n,k,((n-1)*(n-2)+2*k)/(2*(n-1)),1,ii);
                    if(ans==-1||!flg)break;
                    if(bns<now){
                        //cout<<"!"<<'\n';
                        now=bns;
                        //cout<<bns<<'\n';
                        b.clear();
                        for(int j=0;j<g.size();j++)
                            b.pb(g[j]);
                    }
                }
                if(ans!=-1){
                    for(int j=0;j<b.size();j++){
                        for(int w=0;w<b[j];w++)
                            cout<<0;
                        if(j!=b.size()-1)cout<<1;
                    }
                    cout<<'\n';
                }
                else cout<<"Impossible\n";
            }
            continue;
        }
        /*if(C){
            if(n==1){

            }
            else{
                if(n*(n+1)/2-1>k)cout<<"Impossible\n";
                else{

                }
            }
            continue;
        }*/
        if(A){
            suc=0;
            for(int len=n;len<=15;len++){
                dfs(0,len,"");
                if(suc)break;
            }
            if(!suc){
                cout<<"Impossible\n";
            }
            continue;
        }
    }
    return 0;
}