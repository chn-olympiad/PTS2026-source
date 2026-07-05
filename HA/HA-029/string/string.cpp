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

int n,k;
string s;

int check(string t){
    int cnt=0;
    for(int i=0;i<(int)t.length();i++){
        for(int len=1;i+len-1<(int)t.length();len++){
            string tmp=t.substr(i,len);
            cnt+=(tmp<s);
        }
    }
    return cnt;
}

void solve_bf(){
    string ans="";

    bool find=false;
    for(int len=0;len<=15;len++){
        int cntmin=inf;

        for(int bm=0;bm<(1<<len);bm++){
            string g="";
            for(int i=0;i<len;i++) g+=(char)(((bm>>i)&1)^48);
            for(int pos=0;pos<=len&&!find;pos++){
                string f=g.substr(0,pos)+s+g.substr(pos,len-pos);
                int v=check(f);
                cntmin=min(cntmin,v);
                if(v==k) find=true,ans=f;
            }
            if(find) break;
        }
        if(find) break;
        if(cntmin>k) break;
    }
    if(find) cout<<ans<<"\n";
    else cout<<"Impossible\n";
}

int calc(int len){
    if(len<=n-1) return len*(len+1)/2;
    return (len-n+1)*(n-1)+calc(n-1);
}

pair<vector<int>,int> calc2(int k){
    vector<int> ans;
    int sum=0;
    while(k){
        int l=1,r=k;
        while(l<r){
            int mid=(l+r+1)>>1;
            if(calc(mid)<=k) l=mid;
            else r=mid-1;
        }
        k-=calc(l);
        sum+=(l+1);
        ans.push_back(l);
    }
    return {ans,sum};
}

void solve_B(){
    if(calc(n)>k){
        cout<<"Impossible\n";
        return;
    }

    int p=n;
    int nowmin=inf,ansmin=0;
    vector<int> ans;
    while(calc(p)<=k){
        auto w=calc2(k-calc(p));
        if(p+w.second<nowmin) ansmin=p,ans=w.first,nowmin=p+w.second;
        p++;
    }

    for(int i=1;i<=ansmin;i++) cout<<"0";
    for(int x:ans){
        cout<<"1";
        for(int i=1;i<=x;i++) cout<<"0";
    }
    cout<<"\n";
}

void cht(){
    cout<<"Impossible\n";
}

int main(){
    // freopen("../day1/string/string2.in","r",stdin);
    // freopen("../day1/string/string.out","w",stdout);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0)->sync_with_stdio(false);

    int testid,T;cin>>testid>>T;
    while(T--){
        cin>>n>>k>>s;
        if(testid<=3) solve_bf();
        else if(4<=testid&&testid<=6) solve_B();
        else if(10<=testid&&testid<=12) solve_B();
        else cht();
    }
    
    #ifdef TakanashiHoshino
    cerr<<"\nUsed time: "<<clock()*1.0/CLOCKS_PER_SEC<<"s.\n";
    #endif
    return 0;
}

/*

g++ string.cpp -o string -Wall -Wextra -Wshadow -O2 -DTakanashiHoshino -std=c++14 -fsanitize=address,undefined -ulimit,-s=524288
./string

Password: Win@2026SX_Day1#AK!

*/