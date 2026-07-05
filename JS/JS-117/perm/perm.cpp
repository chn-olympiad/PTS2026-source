// 2026 Interactive!
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
template<typename T>
void chmax(T &x,T y){
    if(x<y) x=y;
}
template<typename T>
void chmin(T &x,T y){
    if(x>y) x=y;
}
namespace Solve{
    map<pii,int> Mem;
    int C,n,Cnt;
    void Init(){
        Mem.clear();
        Mem[make_pair(0,n-1)]=n;
        Cnt=0;
    }
    int Query(int l,int r){
        if(Mem.count(make_pair(l,r))) 
            return Mem[make_pair(l,r)];
        if(Cnt==600000) return -1;
        Cnt++;
        return Mem[make_pair(l,r)]=query(l,r);
    }
    struct Node{
        int l,r,w,dir;
        int len;
        Node(int _l,int _r,int _w,int _d){
            l=_l; r=_r; w=_w; dir=_d;
            len=r-l;
        }
        bool operator<(const Node &b)const{
            return w!=b.w?w<b.w:len>b.len;
        }
    };
    vector<Node> a;
    vector<int> fill_rest(vector<int> ans){
// #ifdef aouei
//         for(int i=0;i<n;i++){
//             cerr<<ans[i]<<' ';
//         }
//         cerr<<'\n';
// #endif
        set<int> rest;
        vector<int> used(n),vis(n);
        for(int i=0;i<n;i++){
            if(ans[i]==-1) rest.insert(i);
            else used[ans[i]]=1;
        }
        deque<int> num;
        for(int i=0;i<n;i++)
            if(!used[i]) num.push_back(i);
        // assert(num.size()==rest.size());
        for(Node cur:a){
            auto lp=rest.lower_bound(cur.l);
            auto rp=rest.upper_bound(cur.r);
            if(lp==rest.end()||rp==rest.begin()) continue;
            if(*lp>cur.r) continue;
            vector<int> pos;
            for(auto it=lp;it!=rp;it=rest.erase(it))
                pos.push_back(*it);
            if(cur.dir) reverse(pos.begin(),pos.end());
            for(int i:pos){
                if(num.front()==cur.w){
                    int x=num.front();
                    num.pop_front();
                    // assert(num.size());
                    ans[i]=num.front();
                    num.pop_front();
                    num.push_front(x);
                }
                else{
                    ans[i]=num.front();
                    num.pop_front();
                }
                // cerr<<"! "<<*it<<' '<<ans[*it]<<'\n';
            }
            vis[cur.w]=1;
        }
// #ifdef aouei
//         // for(int i=0;i<n;i++){
//         //     cerr<<maxn[i]<<' ';
//         // }
//         // cerr<<'\n';
//         for(int i=0;i<n;i++){
//             cerr<<ans[i]<<' ';
//         }
//         cerr<<"\n\n";
// #endif
        return ans;
    }
    vector<int> solve2(){ 
        vector<int> ans(n,-1);
        int lx=0,rx=n-1,midx;
        while(lx<rx){
            midx=lx+rx>>1;
            if(Query(0,midx)>0) rx=midx;
            else lx=midx+1;
        }
        ans[lx]=0;
        int l=lx,r=lx;
        //cerr<<"! "<<l<<' '<<r<<'\n';
        int lst=1;
        for(int w=1;w<n;w++){
            if(r==n-1||l>0&&Query(0,r)>w){
                lx=0; rx=l-1;
                while(lx<rx){
                    midx=lx+rx+1>>1;
                    if(Query(midx,r)>w) lx=midx;
                    else rx=midx-1;
                }
                ans[lx]=w;
                w=Query(lx,r)-1;
                l=lx;
                if(lx+1<=r){
                    Mem[{lx+1,r}]=lst;
                    a.push_back(Node(lx+1,r,lst,1));
                }
            }
            else{
                lx=r+1; rx=n-1;
                while(lx<rx){
                    midx=lx+rx>>1;
                    if(Query(l,midx)>w) rx=midx;
                    else lx=midx+1;
                }
                ans[lx]=w;
                w=Query(l,lx)-1;
                r=lx;
                if(l<=lx-1){
                    Mem[{l,lx-1}]=lst;
                    a.push_back(Node(l,lx-1,lst,0));
                }
            }
            lst=w+1;
            //cerr<<"! "<<w<<' '<<l<<' '<<r<<' '<<lx<<'\n';
        }
        a.push_back(Node(0,n-1,n,0));
        return fill_rest(ans);
    }
    vector<int> solve3(){ // 2n + log n
        vector<int> ans(n,-1);
        int lx=0,rx=n-1,midx;
        while(lx<rx){
            midx=lx+rx>>1;
            if(Query(0,midx)>0) rx=midx;
            else lx=midx+1;
        }
        ans[lx]=0;
        int l=lx,r=lx;
        //cerr<<"! "<<l<<' '<<r<<'\n';
        int lst=1;
        for(int w=1;w<n;w++){
            if(r==n-1||l>0&&Query(0,r)>w){
                lx=0;
                for(int i=l-1;i>0;i--){
                    if(Query(i,r)>w){
                        lx=i; break;
                    }
                }
                ans[lx]=w;
                w=Query(lx,r)-1;
                l=lx;
                if(lx+1<=r){
                    Mem[{lx+1,r}]=lst;
                    a.push_back(Node(lx+1,r,lst,1));
                }
            }
            else{
                lx=n-1;
                for(int i=r+1;i<n-1;i++){
                    if(Query(l,i)>w){
                        lx=i; break;
                    }
                }
                ans[lx]=w;
                w=Query(l,lx)-1;
                r=lx;
                if(l<=lx-1){
                    Mem[{l,lx-1}]=lst;
                    a.push_back(Node(l,lx-1,lst,0));
                }
            }
            lst=w+1;
            //cerr<<"! "<<w<<' '<<l<<' '<<r<<' '<<lx<<'\n';
        }
        a.push_back(Node(0,n-1,n,0));
        return fill_rest(ans);
    }
    vector<int> solve4(){ 
        vector<int> ans(n,-1);
        int lx=0,rx=n-1,midx;
        while(lx<rx){
            midx=lx+rx>>1;
            if(Query(0,midx)>0) rx=midx;
            else lx=midx+1;
        }
        ans[lx]=0;
        int l=lx,r=lx;
        //cerr<<"! "<<l<<' '<<r<<'\n';
        int lst=1;
        for(int w=1;w<n;w++){
            if(r==n-1||l>0&&Query(l-1,r)>w){
                lx=l-1;
                ans[lx]=w;
                l=lx;
                if(lx+1<=r){
                    Mem[{lx+1,r}]=lst;
                    a.push_back(Node(lx+1,r,lst,1));
                }
            }
            else{
                lx=r+1;
                ans[lx]=w;
                r=lx;
                if(l<=lx-1){
                    Mem[{l,lx-1}]=lst;
                    a.push_back(Node(l,lx-1,lst,0));
                }
            }
            lst=w+1;
            //cerr<<"! "<<w<<' '<<l<<' '<<r<<' '<<lx<<'\n';
        }
        a.push_back(Node(0,n-1,n,0));
        return fill_rest(ans);
    }
    vector<int> main(){
        a.clear();
        //if(C<=3) return solve1();
        if(C==13||C==14) return solve2();
        if(C==11||C==12) return solve4();
        return solve3();
    }
}
void init(int c,int t){
// #ifdef aouei
//     assert(freopen("perm_test.out","w",stderr));
// #endif
    // assert(freopen("perm.in","r",stdin));
    // assert(freopen("perm.out","w",stdout));
    Solve::C=c;
    return ;
}
vector<int> perm(int n){
    Solve::n=n;
    Solve::Init();
    return Solve::main();
}