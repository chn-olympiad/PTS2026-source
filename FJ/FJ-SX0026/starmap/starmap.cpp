#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pint;
void report(int c);
void invert(std::vector<int> s);
void init(int c,int t){

}
const int N=505;
bitset<N> g[N];
void cr(int n){
    for(int i=1;i<=n;++i) g[i].reset();
}
int qy(int u,int v){
    return g[u][v];
}
void my(int u,int v){
    g[u][v]=g[u][v]^1;
    g[v][u]=g[v][u]^1;
}
int ct(int n){
    int cnt=0;
    for(int i=1;i<=n;++i){
        for(int j=i+1;j<=n;++j) cnt+=1-g[i][j];
    }
    return cnt;
}
int qdu(int u){
    return g[u].count()-g[u][u];
}
bitset<N> tb;
void work(vector<vector<int> > & ans,vector<int> s){
    int sz=s.size();
    tb.reset();
    for(int i=0;i<sz;++i){
        tb[s[i]]=1;
    }
    for(int i=0;i<sz;++i){
        g[s[i]]^=tb;
    }
    ans.push_back(s);
}
void work2(int n,int k,vector<vector<int> > & ans,vector<int> s4){
    vector<int> s;
    for(int i=1;i<=n&&(int)s.size()<k-2;++i){
        if(find(s4.begin(),s4.end(),i)==s4.end()){
            s.push_back(i);
        }
    }
    for(int i=0;i<4;++i){
        int j=(i+1)%4;
        s.push_back(s4[i]);
        s.push_back(s4[j]);
        work(ans,s);
        s.pop_back();
        s.pop_back();
    }
}
void work3(int n,int k,vector<vector<int> >& ans,vector<int> s5){
    //012,034
    work2(n,k,ans,vector<int>{s5[0],s5[1],s5[3],s5[4]});
    work2(n,k,ans,vector<int>{s5[0],s5[2],s5[1],s5[3]});
}
void initv(int n,vector<int>& vis,vector<int>& v1,vector<pint>& v2,vector<int>& v3,vector<pint>& v4,vector<pint>& v5){
    for(int i=2;i<=n;++i){
        if(!vis[i]){
            vis[i]=1;
            int o=0;
            for(int j=i+1;j<=n;++j){
                if(qy(i,j)){
                    o=j;
                    break;
                }
            }
            if(o){
                int j=o;
                vis[j]=1;
                if(qy(1,i)){
                    if(qy(1,j)){
                        v5.push_back(pint(i,j));
                    }
                    else{
                        v4.push_back(pint(i,j));
                    }
                }
                else{
                    if(qy(1,j)){
                        v4.push_back(pint(j,i));
                    }
                    else{
                        v2.push_back(pint(i,j));
                    }
                }
            }
            else{
                if(qy(1,i)) v3.push_back(i);
                else v1.push_back(i);
            }
        }
    }
}
mt19937 rnd(time(0));
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
//    cout << n << " " << m << " " <<k <<  " " << p << endl;
AWA:
int D=0;
    vector<vector<int> > ans;
    cr(n);
    for(int i=1;i<=n;++i){
        for(int j=i+1;j<=n;++j){
            my(i,j);
        }
    }
    for(int i=0;i<m;++i) my(u[i],v[i]);
    if(k==2){
        for(int i=1;i<=n;++i){
            for(int j=i+1;j<=n;++j){
                if(qy(i,j)){
                    work(ans,vector<int>{i,j});
                }
            }
        }
    }
    else if(k==3){
        for(int i=2;i<=n;++i){
            for(int j=i+1;j<=n;++j){
                if(qy(i,j)){
                    work(ans,vector<int>{1,i,j});
                }
            }
        }
        for(int i=2,j=0;i<=n;++i){
            if(qy(1,i)){
                if(!j) j=i;
                else{
                    work(ans,vector<int>{1,i,j});
                    j=0;
                }
            }
        }
    }
//    else if(k&1){
//        int ans=0;
//        for(int i=1;i<=n;++i){
//            int c=0;
//            for(int j=1;j<=n;++j){
//                if(i!=j&&qy(i,j)) ++c;
//            }
//            ans+=(c&1);
//        }
//        ans/=2;
//        report(n*(n-1)/2-ans);
//        return;
//    }
//    else if(1){
////        report(n*(n-1)/2-1000);
//        report(0);
//        return;
//    }
    else{
        for(int i=0,R=rnd()%(n*2+1);i<=R;++i){
            vector<int> p;
            for(int j=1;j<=n;++j) p.push_back(j);
            shuffle(p.begin(),p.end(),rnd);
            vector<int> s(p.begin(),p.begin()+k);
//            vector<int> s;
//            for(int j=1;j<=n;++j){
//                if(rnd()&1) s.push_back(j);
//            }
            work(ans,s);
        }
        if(k%2==0){
            vector<int> f(n+1,0x3f3f3f3f),pre(n+1,-1);
            if(k%4==0&&(rnd()&1)){
                f[1]=0;
                f[2]=0;
            }
            else{
                f[0]=0;
                f[1]=0;
            }
            while(1){
                bool flag=0;
                for(int j=0;j<=n;++j){
                    for(int o=max(0,k-(n-j));o<=min(j,k);++o){
                        int to=j-o+k-o;
//                        if(to<0||to>n){
//                            cout << n << " " <<k << " " << j << " " <<o << " " << to << endl;
//                            goto QwQ;
//                        }
                        if(f[j]+1<f[to]){
                            f[to]=f[j]+1;
                            pre[to]=j;
                            flag=1;
                        }
                    }
                }
                if(!flag) break;
            }
            while(1){
                vector<int> v1,v2;
                for(int i=1;i<=n;++i){
                    int du=qdu(i);
                    if(du&1) v1.push_back(i);
                    else v2.push_back(i);
                }
                int u=v1.size();
                if(f[u]==0) break;
                int v=pre[u];
                int o=(v-u+k)/2;
                vector<int> s;
                for(int i=0;i<o;++i){
                    s.push_back(v2[i]);
                }
                for(int i=0;i<k-o;++i){
                    s.push_back(v1[i]);
                }
                work(ans,s);
            }
        }
        for(int i=2;i<=n;++i){
            for(int j=2,o=0;j<=n;++j){
                if(j==i) continue;
                if(qy(i,j)){
                    if(!o) o=j;
                    else{
                        work2(n,k,ans,vector<int>{1,j,i,o});
                        o=0;
                    }
                }
            }
        }


        #define tak(a,b,v) int a=v.back();v.pop_back();int b=v.back();v.pop_back();
        #define tak2(a,b,v) int a=v.back().first,b=v.back().second;v.pop_back();

        while(1){

            vector<int> vis(n+1,0);
            vector<int> v1;
            vector<pint> v2;
            vector<int> v3;
            vector<pint> v4;
            vector<pint> v5;
            initv(n,vis,v1,v2,v3,v4,v5);

            if(v4.size()>=2){
                tak2(a,b,v4);
                tak2(c,d,v4);
                work3(n,k,ans,vector<int>{1,a,b,c,d});
            }
            else if(v4.size()>=1&&v5.size()>=1){
                tak2(a,b,v4);
                tak2(c,d,v5);
                work3(n,k,ans,vector<int>{1,a,b,c,d});
            }
            else if(v4.size()>=1&&v2.size()>=1){
                tak2(a,b,v4);
                tak2(c,d,v2);
                work3(n,k,ans,vector<int>{1,a,b,c,d});
            }
            else if(v4.size()>=1&&v3.size()>=2){
                tak2(a,b,v4);
                tak(c,d,v3);
                work3(n,k,ans,vector<int>{1,a,b,c,d});
            }
            else if(v4.size()>=1&&v1.size()>=2){
                tak2(a,b,v4);
                tak(c,d,v1);
                work3(n,k,ans,vector<int>{1,a,b,c,d});
            }
            else{
//                    cout << v1.size() << " " <<v2.size() << " " << v3.size() << " " << v4.size() << " " << v5.size() << endl;
                break;
            }
        }
        while(1){

            vector<int> vis(n+1,0);
            vector<int> v1;
            vector<pint> v2;
            vector<int> v3;
            vector<pint> v4;
            vector<pint> v5;
            initv(n,vis,v1,v2,v3,v4,v5);
//            cout << v1.size() << " " << v2.size() << " " << v3.size() << " " <<v4.size() << " " << v5.size() << endl;

            if(v5.size()>=2){
                tak2(a,b,v5);
                tak2(c,d,v5);
                work3(n,k,ans,vector<int>{1,a,b,c,d});
            }
            else if(v5.size()>=1&&v3.size()>=2){
                tak2(a,b,v5);
                tak(c,d,v3);
                work3(n,k,ans,vector<int>{1,a,b,c,d});
            }
            else if(v5.size()>=1&&v2.size()>=1){
                tak2(a,b,v5);
                tak2(c,d,v2);
                work3(n,k,ans,vector<int>{1,a,b,c,d});
            }
            else if(v3.size()>=4){
                tak(a,b,v3);
                tak(c,d,v3);
                work3(n,k,ans,vector<int>{1,a,b,c,d});
            }
            else if(v5.size()>=1&&v3.size()>=1&&v1.size()>=1){
                tak2(a,b,v5);
                int c=v3.back();v3.pop_back();
                int d=v1.back();v1.pop_back();
                work3(n,k,ans,vector<int>{1,a,b,c,d});
            }


            else{
//                    cout << v1.size() << " " <<v2.size() << " " << v3.size() << " " << v4.size() << " " << v5.size() << endl;
//                        cout << 1 << endl;
                    if(k%4==3&&(int)v3.size()>=2) goto AWA;
                    if(k%4==0&&((int)v5.size()>=1||(int)v3.size()>=1||(int)v4.size()>=1)) goto AWA;
                    if(k%4==2&&(int)v5.size()>=1) goto AWA;
//                    if(k%4==3&&(int)v3.size()>=2) ++D;
//                    if(k%4==0&&(int)v5.size()>=1) D+=2;
//                    if(k%4==2&&(int)v5.size()>=1) D+=3;
                break;
            }
        }
        #undef tak
        #undef tak2
    }
    QwQ:;
//    cout << k << ' ';
    if((int)ans.size()>p&&(n<=70)) goto AWA;
    report(ct(n)+D);
    if((int)ans.size()<=p) for(auto s:ans) invert(s);
}
/*

  g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

*/
