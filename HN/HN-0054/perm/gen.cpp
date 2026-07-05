#include<bits/stdc++.h>

using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int,int>;
using pll = pair<ll,ll>;

#define popc __builtin_popcount
#define eb emplace_back
#define ep emplace
#define mp make_pair
#define fi first
#define se second
#define all(x) x.begin(),x.end()
#define ffor(i,l,r) for(int i=(l),_=(r);i<=_;i++)
#define rfor(i,r,l) for(int i=(r),_=(l);i>=_;i--)

// struct FastIO{
// #define SZ (1<<20)
// char *p1,*p2,*p3,in[SZ],out[SZ];
// #define flush() (fwrite(p3=out,1,SZ,stdout),0)
// #define pc(ch) ((p3==out+SZ&&flush()),*p3++=ch)
// #define gc() (p1==p2&&(p2=(p1=in)+fread(in,1,SZ,stdin),p1==p2)?EOF:*p1++)
// FastIO():p1(in),p2(in),p3(out){}
// ~FastIO(){fwrite(out,1,p3-out,stdout);}
// template 
// }IO;

random_device rd;
mt19937 rng(rd());

typedef array<int,3> ar3;

int main(){
    cin.tie(0)->ios::sync_with_stdio(0);
    int n=1e2;
    cout<<0<<' '<<10<<'\n';
    ffor(T,1,10){
        cout<<n<<'\n';
        vector<int>p(n);
        ffor(i,0,n-1)p[i]=i;
        shuffle(all(p),rng);
        ffor(i,0,n-1)cout<<p[i]<<' ';
        cout<<'\n';
    }
    return 0;
}
//code.cpp
//g++ -O2 code.cpp -o code -Wall -Wextra -fsanitize=address,leak,undefined -Dmydebug -std=gnu++14 && time ./code < code.in > code.out
//g++ -O2 code.cpp -o code -Wall -Wextra -std=gnu++14 && time ./code
//diff code.out code.ans -b -q
//随机 单调性 周期 双射 不变量 手玩 多角度 生成 分类 冥想