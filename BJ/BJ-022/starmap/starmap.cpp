#include<bits/stdc++.h>
#include "starmap.h"
int subid;
void init(int c, int t) {
    subid=c;
    return;
}
namespace _____{
    using namespace std;
    const int N=550,MS=3e5+10;
    int n,m,k;
    int du[N];bool e[N][N];
    namespace sub1{
        int id[N][N],tot=0;
        bitset<N> bs[N];
        vector<int> vec[N];
        bool ok[MS];
        vector<int> opx(vector<int> a,vector<int> b){
            vector<int> res;
            for(auto ed:a) ok[ed]=1;
            for(auto ed:b) if(!ok[ed]) res.push_back(ed);else ok[ed]=0;
            for(auto ed:a) if(ok[ed]) res.push_back(ed),ok[ed]=0;
            return res;
        }
        void insert(bitset<N> bst,vector<int> op){
            for(int i=tot;i>=1;i--){
                if(bst.test(i)){
                    if(bs[i].none()){
                        bs[i]=bst;vec[i]=op;
                        return ;
                    }else{
                        bst^=bs[i];
                        op=opx(vec[i],op);
                    }
                }
            }
        }
        void get(){
            for(int i=tot;i>=1;i--){
                for(int j=i+1;j<=tot;j++){
                    if(bs[j].test(i)){
                        bs[j]^=bs[i];vec[j]=opx(vec[j],vec[i]);
                    }
                }
            }
        }
        void main(){
            tot=0;
            for(int i=1;i<=n;i++){
                for(int j=i+1;j<=n;j++){
                    id[i][j]=++tot;
                }
            }
            for(int i=1;i<=tot;i++){
                bs[i].reset();vec[i].clear();
            }
            int U=(1<<n)-1;
            for(int i=0;i<=U;i++){
                if(__builtin_popcount(i)==k){
                    bitset<N> bst;
                    for(int x=0;x<n;x++){
                        for(int y=0;y<n;y++){
                            if(x<y)if((i>>x)&1)if((i>>y)&1){
                                bst.set(id[x+1][y+1],1);
                            }
                        }
                    }vector<int> op(1,i);
                    insert(bst,op);
                }
            }
            get();
            vector<int> vc,now;

            bitset<N> bst,tbst;
            for(int i=1;i<=n;i++){
                for(int j=i+1;j<=n;j++){
                    if(e[i][j]) bst.set(id[i][j],1);
                }
            }tbst=bst;
            mt19937_64 rng(0);
            int ans=0;
            for(int Tp=1;Tp<=100;Tp++){
            bst=tbst;now.clear();
            for(int T=1;T<=50000;T++){
                int pos=rng()%tot+1;
                while(bs[pos].none()) pos=rng()%tot+1;
                if((bst^bs[pos]).count()>=bst.count()){
                    bst^=bs[pos];now=opx(now,vec[pos]);
                }if(bst.count()>ans){
                    ans=bst.count();vc=now;
                }
            }}
            report(ans);
            for(auto ed:vc){
                vector<int> tmp;
                for(int x=0;x<n;x++){
                    if((ed>>x)&1) tmp.push_back(x+1);
                }invert(tmp);
            }
        }
    }
    namespace sub2{
        vector<vector<int>> vec;
        void op(int x,int y,int z){
            e[x][y]^=1;e[y][x]^=1;
            e[x][z]^=1;e[z][x]^=1;
            e[y][z]^=1;e[z][y]^=1;
            vector<int> tmp;
            tmp.push_back(x);
            tmp.push_back(y);
            tmp.push_back(z);
            vec.push_back(tmp);
        }
        void main(){
            vec.clear();
            for(int i=n;i>=4;i--){
                vector<int> num;
                for(int j=1;j<i;j++){
                    if(!e[j][i]) num.push_back(j);
                }if(num.size()%2==1){
                    num.pop_back();
                }
                while(num.size()){
                    int x=num.back();num.pop_back();
                    int y=num.back();num.pop_back();
                    op(i,x,y);
                }
            }
            if(e[1][2]+e[1][3]+e[2][3]<=1){
                op(1,2,3);
            }
            int ans=0;
            for(int i=1;i<=n;i++){
                for(int j=1;j<=n;j++){
                    ans+=e[i][j];
                }
            }report(ans/2);
            for(auto ed:vec) invert(ed);
        }
    }
    void starmap(int _n, int _m, int _k, int p, vector<int> U,
    vector<int> V) {
        n=_n,m=_m,k=_k;
        for(int i=1;i<=n;i++) du[i]=0;
        for(int i=0;i<m;i++) du[U[i]]++;
        for(int i=0;i<m;i++) du[V[i]]++;
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++) e[i][j]=0;
        for(int i=0;i<m;i++) e[U[i]][V[i]]=1,e[V[i]][U[i]]=1;
        if(subid>=5&&subid<=7){
            int ans=0,ans2=0;
        int w=__gcd(k-1,2);
        //cout<<ca<<' '<<cb<<' '<<w<<endl;
        for(int i=1;i<=n;i++){
            //cout<<du[i]<<' ';
            int val=du[i];
            while(val+w<=(n-1)) val+=w;
            ans+=val;
        }ans/=2;
        w=__gcd(k*(k-1)/2,2);
        ans2=m;while(ans2+w<=(n-1)*n/2) ans2+=w;
        ans=min(ans,ans2);report(ans);
        }else{
            sub1::main();
        
        }
    } 
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    _____::starmap(n,m,k,p,u,v);
}
