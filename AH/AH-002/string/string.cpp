#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=205,K=3005,inf=1e9;
int cid,T,n,kk,k;
string ss,as;
int al;
int chk(string a,string b){
    int la=a.size(),lb=b.size(),res=0;
    for(int i=0;i<la;++i){
        for(int j=i;j<la;++j){
            if(a[j]>b[j-i]) break;
            if(a[j]<b[j-i]){res+=la-j;break;}
            if(j==i+lb-1) break;
            res++;
        }
    }
    return res;
}
namespace sub1{
    void wk(){
        for(int l=0;l<=15;++l) for(int l1=0;l1<=l;++l1){
            for(int s1=0;s1<(1<<l1);++s1) for(int s2=0;s2<(1<<(l-l1));++s2){
                string ns="\0";
                for(int j=0;j<l1;++j) ns+=s1&(1<<j)?'1':'0';
                ns+=ss;
                for(int j=0;j<l-l1;++j) ns+=s2&(1<<j)?'1':'0';
                if(chk(ns,ss)==k){cout<<ns<<'\n';return;}
            }
        }
        cout<<"Impossible"<<'\n';
    }
}
namespace sub2{
    void wk(){
        k-=chk(ss,ss);
        if(k<0){cout<<"Impossible"<<'\n';return;}
        string ns=ss;
        for(int i=1;k-(n-1)>=0;i++) ns='0'+ns,k-=n-1;
        for(int i;k;){
            ns='1'+ns;
            for(i=1;i*(i+1)/2<=k;++i);
            i--;
            for(int j=1;j<=i;++j) ns='0'+ns;
            k-=i*(i+1)/2;
        }
        cout<<ns<<'\n';
    }
}
void dfs(string now,int l){
    int x=chk(now,ss);
    if(l>=al||x>k) return;
    if(x==k){al=l;as=now;return;}
    dfs(now+'0',l+1),dfs(now+'1',l+1);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>cid>>T;
    while(T--){
        cin>>n>>k>>ss;kk=k;
        if(cid<=3){sub1::wk();continue;}
        if(cid<=6){sub2::wk();continue;}
        al=inf;
        int cs=chk(ss,ss),al1=-1;
        for(int l1=0;l1<=k;++l1){
            for(int l2=0;l2<=k;++l2){
                int s=cs;
                for(int j=1;j<=l1+l2;++j) s+=n+j;
                s-=l2;
                if(s==k&&(l1+l2<al)){
                    al=l1+l2,al1=l1;
                }
                if(s>k) break;
            }
        }
        if(al1==-1) cout<<"Impossible"<<'\n';
        else{
            as=ss;
            for(int i=1;i<=al1;++i) as='0'+as;
            for(int i=1;i<=al-al1;++i) as=as+'0';
            cout<<as<<'\n';
        }
    }
    return 0;
}