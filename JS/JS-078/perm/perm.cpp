#include<bits/stdc++.h>
#include "perm.h"
#define fir first
#define sec second
#define pb push_back
#define mp make_pair
#define lc(p) (p<<1)
#define rc(p) (p<<1|1)
#define gc getchar
#define pc putchar
#define pcn putchar('\n')
#define pck putchar(' ')

using namespace std;

int read(){
    int f=1,x=0;
    char ch=gc();
    while(ch!='-' && !isdigit(ch))ch=gc();
    if(ch=='-'){
        f=-1;
        ch=gc();
    }
    while(isdigit(ch)){
        x=(x<<3)+(x<<1)+(ch^48);
        ch=gc();
    }
    return f*x;
}

void print(int x){
    if(x<0){
        pc('-');
        x=-x;
    }
    if(x<10){
        pc(x^48);
        return;
    }
    print(x/10);
    pc((x%10)^48);
}

int testcase=0,T=0;
void init(int c,int t){
    testcase=c,T=t;
    return;
}

bool isin[30030][30030];

int L[30030],R[30030];
int ans[30030];
int a[30030];
int finished;
void dfs(int dep,int n){
   // cout<<"dfs"<<dep<<' '<<n<<endl;
    if(finished)return;
    if(dep>=n){
        finished=1;
        return;
    }
    if(L[dep]){
        dfs(dep+1,n);
        return;
    }
    for(int i=0;i<n;i++){
        if(isin[dep][i] && !L[dep] && !R[i]){
            L[dep]=R[i]=1;
            ans[i]=dep;
            dfs(dep+1,n);
            if(finished)return;
            L[dep]=R[i]=0;
        }
    }
}

bool cmp(const int &a,const int &b){
    return a>b;
}

bool isfr[30030],isla[30030];

std::vector<int> perm(int n){
    if(testcase<=3){
        memset(ans,0,sizeof(ans));
        finished=0;
        memset(isin,true,sizeof(isin));
        memset(L,0,sizeof(L));
        memset(R,0,sizeof(R));
        for(int i=0;i<n;i++){
            int startid=0;
            if(testcase<=3)startid=i;
            else startid=i+1;;
            for(int j=startid;j<n;j++){
                int x=query(i,j);
                for(int v=0;v<x;v++){
                    for(int l=0;l<i;l++)isin[v][l]=0;
                    for(int r=j+1;r<n;r++)isin[v][r]=0;
                }
                for(int l=i;l<=j;l++)isin[x][l]=0;
            }
        }
        for(int i=0;i<n;i++){
            int pos=-1,ok=1;
            for(int j=0;j<n;j++){
                if(isin[i][j] && pos==-1)pos=j;
                else if(isin[i][j] && pos!=-1){
                    ok=0;
                    break;
                }
            }
            if(ok)L[i]=R[pos]=1,ans[pos]=i;
        }
        dfs(0,n);
        vector<int> ansv;
        ansv.clear();
        for(int i=0;i<n;i++)ansv.pb(ans[i]);
        return ansv;
    }else if((testcase<=8) || (testcase!=11 && testcase!=12)){
        memset(ans,0,sizeof(ans));
        finished=0;
        memset(isin,true,sizeof(isin));
        memset(L,0,sizeof(L));
        memset(R,0,sizeof(R));
        int pos0=0;
        for(int i=20;i>=0;i--){
            int xxxx=(pos0|(1<<i));
            //cout<<i<<' '<<xxxx<<' '<<n<<' '<<pos0<<' '<<endl;
            if(xxxx>=n)continue;
            //cout<<(query(0,pos0|(1<<i)))<<endl;
            if(query(0,xxxx)==0)pos0=xxxx;
        }
        if(query(0,0)==1)pos0=0;
        else pos0++;
        //cout<<"pos:"<<pos0<<endl;
        for(int i=0;i<n;i++){
            int startid=i+1;
            if(i>pos0)continue;
            for(int j=startid;j<n;j++){
                if(i<pos0 && j<pos0)continue;
                if(i>pos0 && j>pos0)continue;
                int x=query(i,j);
                for(int v=0;v<x;v++){
                    for(int l=0;l<i;l++)isin[v][l]=0;
                    for(int r=j+1;r<n;r++)isin[v][r]=0;
                }
                for(int l=i;l<=j;l++)isin[x][l]=0;
            }
        }
        for(int i=0;i<n;i++){
            int pos=-1,ok=1;
            for(int j=0;j<n;j++){
                if(isin[i][j] && pos==-1)pos=j;
                else if(isin[i][j] && pos!=-1){
                    ok=0;
                    break;
                }
            }
            if(ok)L[i]=R[pos]=1,ans[pos]=i;
        }
        L[0]=R[pos0]=1,ans[pos0]=0;
        dfs(0,n);
        vector<int> ansv;
        ansv.clear();
        for(int i=0;i<n;i++)ansv.pb(ans[i]);
        return ansv;
    }if(11<=testcase && testcase<=12){
        for(int i=0;i<n;i++)isfr[i]=isla[i]=0;
        int pos0=0;
        for(int i=20;i>=0;i--){
            int xxxx=(pos0|(1<<i));
            //cout<<i<<' '<<xxxx<<' '<<n<<' '<<pos0<<' '<<endl;
            if(xxxx>=n)continue;
            //cout<<(query(0,pos0|(1<<i)))<<endl;
            if(query(0,xxxx)==0)pos0=xxxx;
        }
        if(query(0,0)==1)pos0=0;
        else pos0++;
        int l=pos0,r=pos0;
        int neednow=1;
        while(l>=1 && r<n-1){
            //cout<<pos0<<' '<<l<<' '<<r<<' '<<query(l-1,r)<<endl;
            if(query(l-1,r)==neednow)isla[neednow]=1,r++;
            else isfr[neednow]=1,l--;
            neednow++;
        }
        if(l<=0){
            for(int i=0;i<n;i++){
                if(!isfr[i] && !isla[i])isla[i]=1;
            }
        }
        if(r>=n-1){
            for(int i=0;i<n;i++){
                if(!isfr[i] && !isla[i])isfr[i]=1;
            }
        }
        vector<int> bk,fr;
        bk.clear(),fr.clear();
        for(int i=0;i<n;i++){
            if(isfr[i])fr.pb(i);
            else bk.pb(i);
        }
        if(!fr.empty())sort(fr.begin(),fr.end(),cmp);
        if(!bk.empty())sort(bk.begin(),bk.end());
        vector<int> ansv;
        for(int i=0;i<fr.size();i++)ansv.pb(fr[i]);
        for(int i=0;i<bk.size();i++)ansv.pb(bk[i]);
        //for(int x:ansv)cout<<x<<' ';
        //pcn;
        return ansv;
    }
    return std::vector<int>{1};
}

/*
luogu:AutumnQ(uid=1038710)
STOSTOSTOSTOSTO LXGOD,TheSky233,rym,czx(AFOed) OrzOrzOrzOrzOrz
STOSTOSTOSTOSTO Cubber,chennie,chenmohan,tkhash,absi2011,offoff,throw_AC,Sving1024 OrzOrzOrzOrzOrz
password:TeamA$2026SX_Day2*AC~
I can't win SX.
I often recall the past.
chennieLS tql for Cubber.

Why changed README.pdf?
I am bad in Jiao1 Hu4,How T1 and T2?
*/
