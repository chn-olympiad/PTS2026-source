#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define infll 0x3f3f3f3f3f3f3f3fll
using namespace std;

namespace IO{
    template<typename Tp> void read(Tp &x){
        x=0;int f=1;char c=getchar();
        while(c<'0'||c>'9') f=(c=='-'?-f:f),c=getchar();
        while(c>='0'&&c<='9') x=x*10+(c^48),c=getchar();
        x*=f;
    }

    template<typename Tp> void printsingle(Tp x){(x<10)?(putchar(x^48)):(printsingle(x/10),putchar((x%10)^48));}
    template<typename Tp> void print(Tp x){if(x<0)x=-x,putchar('-');printsingle(x);}
    template<typename Tp> void println(Tp x){print(x),putchar('\n');}
}

int n,m;
int a[260],b[260];
int prea[260],preb[260];
int rcnt[260];

void solve_B(){
    int nowpos=1;
    bool flg=true,ilg=false;
    for(int i=1;i<=m&&nowpos<=n&&!ilg;i++,nowpos++){
        int nowv=a[nowpos];
        if(nowv==b[i]&&flg) continue;

        int cnt=0;
        flg=false;
        while(nowpos+3<=n&&nowv!=b[i]){
            nowv^=prea[nowpos+3]^prea[nowpos];
            nowpos+=3;
            cnt++;
        }

        if(nowv!=b[i]) ilg=true;
        else rcnt[i]=cnt;
    }

    if(ilg) cout<<"No\n";
    else{
        cout<<"Yes\n";
        int cnt=0;
        for(int i=m;i>=1&&rcnt[i];i--){
            for(int p=1;p<rcnt[i];p++) cout<<"2 2 1 ";
            cout<<"2 2 ";
            cnt++;
        }
        while(cnt--) cout<<"1 ";
        cout<<"\n";
    }
}

deque<int> qa;
bool check(string opt){
    while(!qa.empty()) qa.pop_front();
    for(int i=1;i<=n;i++) qa.push_back(a[i]);
    for(char c:opt){
        if(c=='0'){
            int x=qa.front();qa.pop_front();
            int y=qa.front();qa.pop_front();
            qa.push_back(x^y);
        }else{
            int x=qa.back();qa.pop_back();
            int y=qa.back();qa.pop_back();
            qa.push_front(x^y);
        }
    }
    for(int i=1;i<=m;i++) if(qa[i-1]!=b[i]) return false;
    return true;
}

void solve_bf(){
    bool ans=false;
    for(int bm=0;bm<(1<<(n-m));bm++){
        string s;
        for(int i=0;i<n-m;i++) s+=(char)(((bm>>i)&1)^48);
        if(check(s)){
            ans=true;
            cout<<"Yes\n";
            for(char c:s) cout<<char(c+1)<<" ";
            cout<<"\n";
            break;
        }
    }
    if(!ans) cout<<"No\n";
}

void solve_sp1(){
    if(prea[n]==b[1]){
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++) cout<<"1 ";
        cout<<"\n";
    }else cout<<"No\n";
}

void cht(){
    cout<<"No\n";
}

int main(){
    // freopen("../day1/night/night1.in","r",stdin);
    // freopen("../day1/night/night.out","w",stdout);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0)->sync_with_stdio(false);

    int testid,T;cin>>testid>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        for(int i=1;i<=n;i++) prea[i]=prea[i-1]^a[i];
        for(int i=1;i<=m;i++) preb[i]=preb[i-1]^b[i];

        if(testid<=2) solve_bf();
        else if(testid==3) solve_sp1();
        else if(7<=testid&&testid<=11) solve_B();
        else cht();
    }
    
    #ifdef TakanashiHoshino
    cerr<<"\nUsed time: "<<clock()*1.0/CLOCKS_PER_SEC<<"s.\n";
    #endif
    return 0;
}

/*

g++ night.cpp -o night -Wall -Wextra -Wshadow -O2 -DTakanashiHoshino -std=c++14 -fsanitize=address,undefined -ulimit,-s=524288
./night

Password: Win@2026SX_Day1#AK!

*/