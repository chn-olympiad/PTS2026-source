#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

const int N=512;
using BS=bitset<N>;
inline pair<int,int> _eg(int a,int b){
    if(a>b)swap(a,b);
    return {a,b};
}
int Test_id;
void init(int c,int t){Test_id=c;return;}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    if(k<=1){
        report(m);
        return;
    }
    BS adj[N],df[N],fm;
    vector<int> c_,o_,fixf;
    if(Test_id>=5&&Test_id<=7){
    	fixf.push_back(1);
	}
    int deg[N];
    memset(deg,0,sizeof(deg));
    for(int i=0;i<=n;i++)adj[i].reset(),df[i].reset();
    for(int i=0;i<m;++i){
        int a=u[i],b=v[i];
        if(a==b)continue;
        if(!adj[a][b]){
            adj[a][b]=1;
            adj[b][a]=1;
            deg[a]^=1;
            deg[b]^=1;
        }
    }
    long long ecnt=1LL*n*(n-1)/2;
    vector<pair<int,int>> rm;
    if(k%4==0){
        if(((ecnt^(long long)m)&1LL)!=0){
            rm.push_back(_eg(1,2));
        }
    }else if(k%2==1){
        int base=((n-1)&1);
        vector<int> S;
        for(int i=1;i<=n;++i){
            if((deg[i]&1)!=base)S.push_back(i);
        }
        int pairs=(int)S.size()/2;
        auto add1=[&](int sPair){
            for(int idx=sPair*2;idx<(int)S.size();idx+=2){
                rm.push_back(_eg(S[idx],S[idx+1]));
            }
        };
        if(k%4==3){
            add1(0);
        }else{
            int req=(int)((ecnt-(long long)m)&1LL);
            if((pairs&1)==req){
                add1(0);
            }else{
                if(pairs>0){
                    int cc=1;
                    while(cc==S[0]||cc==S[1])++cc;
                    rm.push_back(_eg(S[0],cc));
                    rm.push_back(_eg(S[1],cc));
                    add1(1);
                }else{
                    rm.push_back({1,2});
                    rm.push_back({1,3});
                    rm.push_back({2,3});
                }
            }
        }
    }
    int best=(int)(ecnt-(long long)rm.size());
    report(best);
    fm.reset();
    for(int i=1;i<=n;++i)fm.set(i);
    for(int i=1;i<=n;++i){
        df[i]=fm;
        df[i].reset(i);
        df[i]^=adj[i];
    }
    for(auto e:rm){
        df[e.first].flip(e.second);
        df[e.second].flip(e.first);
    }
    const int bsz=k+2;
    for(int i=1;i<=bsz;++i)c_.push_back(i);
    for(int i=bsz+1;i<=n;++i)o_.push_back(i);
    BS c_mk;
    c_mk.reset();
    for(int i=1;i<=bsz;++i)c_mk.set(i);
    for(int i=1;i<=k-2;++i)fixf.push_back(i);
    auto update1=[&](vector<int> s){
        BS mk;
        mk.reset();
        for(int x:s)mk.set(x);
        for(int x:s){
            df[x]^=mk;
            df[x].reset(x);
        }
        invert(s);
    };
    int outSz=(int)o_.size();
    for(int ii=0;ii<outSz;++ii){
        for(int jj=ii+1;jj<outSz;++jj){
            if(df[o_[ii]][o_[jj]]){
                vector<int> S=fixf;
                S.push_back(o_[ii]);
                S.push_back(o_[jj]);
                update1(S);
            }
        }
    }
    for(int xx=0;xx<outSz;++xx){
        BS dxBits=(df[o_[xx]]&c_mk);
        bool fa=((k%2)==0)&&((((int)dxBits.count())&1)==1);
        vector<int> p1;
        for(int pos=0;pos<bsz;++pos){
            if(df[o_[xx]][c_[pos]]^fa)p1.push_back(pos);
        }
        vector<array<int,3>> p3;
        while(p1.size()>=3){
            int aa=p1.back();p1.pop_back();
            int bb=p1.back();p1.pop_back();
            int cc=p1.back();p1.pop_back();
            p3.push_back({aa,bb,cc});
        }
        int cd[3],cnt=0;
        if(p1.size()==1){
            for(int i=0;i<bsz&&cnt<3;++i){
                if(i!=p1[0])cd[cnt++]=i;
            }
            p3.push_back({p1[0],cd[0],cd[1]});
            p3.push_back({p1[0],cd[0],cd[2]});
            p3.push_back({p1[0],cd[1],cd[2]});
        }else if(p1.size()==2){
            for(int i=0;i<bsz&&cnt<2;++i){
                if(i!=p1[0]&&i!=p1[1])cd[cnt++]=i;
            }
            p3.push_back({p1[0],cd[0],cd[1]});
            p3.push_back({p1[1],cd[0],cd[1]});
        }
        for(auto tr:p3){
            vector<int> S;
            S.push_back(o_[xx]);
            for(int pos=0;pos<bsz;++pos)if(pos!=tr[0]&&pos!=tr[1]&&pos!=tr[2]){
                S.push_back(c_[pos]);
            }
            update1(S);
        }
    }
    int degg[N];
    memset(degg,0,sizeof(degg));
    for(int i=0;i<bsz;++i){
        BS tmp=(df[c_[i]]&c_mk);
        degg[i]=(int)(tmp.count()&1ULL);
    }
    int s=0;
    if(((bsz*(bsz-1)/2)&1)==0){
    	for(int i=0;i<bsz;++i){
	        for(int j=i+1;j<bsz;++j){
	            if(df[c_[i]][c_[j]])s^=1;
	        }
	    }
    }else{
        long long w0=0;
        int r0[N];
        memset(r0,0,sizeof(r0));
        if(((bsz-1)&1)==1){
            for(int i=0;i<bsz;++i)r0[i]=degg[i];
        }
        for(int i=0;i<bsz;++i){
            for(int j=i+1;j<bsz;++j){
                if((df[c_[i]][c_[j]]?1:0)^r0[i]^r0[j])++w0;
            }
        }
        s=(w0>(1LL*bsz*(bsz-1)/4))?1:0;
    }
    int rr[N];
    memset(rr,0,sizeof(rr));
    if(((bsz-1)&1)==1){
        for(int i=0;i<bsz;++i)rr[i]=degg[i]^s;
    }
    vector<pair<int,int>> op2;
    for(int i=0;i<bsz;++i){
        for(int j=i+1;j<bsz;++j){
            if((df[c_[i]][c_[j]]?1:0)^s^rr[i]^rr[j])op2.push_back({i,j});
        }
    }
    for(auto pr:op2){
        vector<int> S;
        for(int pos=0;pos<bsz;++pos)if(pos!=pr.first&&pos!=pr.second){
            S.push_back(c_[pos]);
        }
        invert(S);
    }
}
