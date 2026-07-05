#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
constexpr int N=505;
typedef bitset<N> bs;

int n,k,p,id,pos,per[N];
bs a[N],tmp[N],b[3000];

mt19937 rng;
uniform_real_distribution<double> rrrng(0,1);

inline void regen(int i){
    bs&b=::b[i];
    shuffle(per,per+n,rng);
    b.reset();
    for(int i=0;i<k;i++)b.set(per[i]);
}

void work(bs x){
    assert((int)x.count()==k);
    vector<int> arr;
    for(int i=0;i<n;i++){
        if(x[i]){
            a[i]^=x;
            arr.push_back(i+1);
        }
    }
    invert(arr);
}

void init(int c,int t){
    id=c;
}

int calc(){
    for(int i=0;i<n;i++)tmp[i]=a[i];
    int ans=-1;
    auto eval=[&](int pp){
        int cnt=0;
        for(int i=0;i<n;i++)cnt+=(int)tmp[i].count()-(int)tmp[i][i];
        cnt>>=1;
        if(cnt>ans)ans=cnt,pos=pp;
    };
    eval(0);
    for(int i=0;i<p;i++){
        bs bb=b[i];
        for(int u=0;u<n;u++){
            if(bb[u]){
                tmp[u]^=bb;
            }
        }
        eval(i+1);
    }
    return ans;
}

void starmap(int _n,int m,int _k,int _p,vector<int> u,vector<int> v){
    n=_n,k=_k,p=_p;
    iota(per,per+n,0);
    for(int i=0;i<n;i++)a[i].reset();
    for(int i=0;i<m;i++)u[i]--,v[i]--,a[u[i]].set(v[i]),a[v[i]].set(u[i]);
    if(k==3){
        vector<int> arr;
        for(int i=0;i<n;i++)if((n-1-(int)a[i].count())&1)arr.push_back(i);
        assert((int)arr.size()%2==0);
        int ans=n*(n-1)/2;
        for(size_t i=0;i<arr.size();i+=2)a[arr[i]].flip(arr[i+1]),a[arr[i+1]].flip(arr[i]),ans--;
        report(ans);
        for(int i=0;i<n;i++){
            vector<int> arr;
            for(int j=0;j<n;j++)if(i!=j&&!a[i][j])arr.push_back(j);
            assert((int)arr.size()%2==0);
            for(size_t j=0;j<arr.size();j+=2){
                bs x;
                x.reset();
                x.set(arr[j]);
                x.set(arr[j+1]);
                x.set(i);
                work(x);
            }
        }
        return;
    }
    if(id&&id<=4){
        uniform_int_distribution<int> rrng(0,p-1);
        for(int i=0;i<p;i++)regen(i);
        int val=calc();
        for(int _=0;_<100;_++){
                        int x=rrng(rng);
            b[p]=b[x];
            regen(x);
            int nval=calc();
            if(nval>=val){
                val=nval;
            }
            else{
                b[x]=b[p];
            }
        }
        report(calc());
        for(int i=0;i<pos;i++){
            work(b[i]);
        }
        return;
    }
    if(k%2==0){
        report(n*(n-1)/2);
    }
    else{
        vector<int> deg(n);
        for(int i=0;i<n;i++){
            deg[i]=a[i].count();
        }
        int cnt=0;
        for(int i=0;i<n;i++){
            if((n-1-deg[i])&1)cnt++;
        }
        assert(cnt%2==0);
        report(n*(n-1)/2-cnt/2);
    }
}
