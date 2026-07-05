#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
namespace sub1{
    int tr[30005];
    map<int,int> ma[30005];
    vector<int> a;
    void init(){
        memset(tr,0,sizeof tr);
    }
    int get(int lt,int rt){
        if(lt==rt)return lt;
        int mid=(lt+rt)>>1;
        int x=query(lt,mid);
        ma[lt][mid]=x;
        if(x){
            return get(lt,mid);
        }else{
            return get(mid+1,rt);
        }
    }
    int querry(int lt,int rt){
        if(ma[lt].count(rt))return ma[lt][rt];
        else return ma[lt][rt]=query(lt,rt);
    }
    std::vector<int> solve(int n){
        // freopen("text.txt","w",stdout);
        init();
        a.clear();
        a.resize(n);
        for(int i=0;i<n;i++){
            a[i]=-1;
            ma[i].clear();
            // tr[i]=query(i,i);
        }
        int lt,rt;
        lt=rt=get(1,n);
        // for(int i=0;i<n;i++){
        //     if(tr[i]==1)lt=rt=i;
        // }
        // if(lt!=get(1,0))cerr<<"11123123";
        int now=1;
        a[lt]=0;
        int ll=querry(0,rt);
        while(lt!=0||rt!=n-1){
            if(lt!=0&&ll!=now){
                for(int i=lt-1;i>=0;i--){
                    int x=querry(i,rt);
                    if(x!=now){
                        for(int j=i;j<=rt&&now<x;j++){
                            if(a[j]!=-1)continue;
                            a[j]=now;
                            now++;
                        }
                        lt=i;
                        break;
                    }
                }
            }else{
                for(int i=rt+1;i<n;i++){
                    int x=querry(lt,i);
                    if(x!=now){
                        for(int j=i;j>=lt&&now<x;j--){
                            if(a[j]!=-1)continue;
                            a[j]=now;
                            now++;
                        }
                        rt=i;
                        if(lt!=0)ll=querry(0,rt);
                        break;
                    }
                }
            }
            // cerr<<lt<<' '<<rt<<' '<<now<<'\n';
        }
        // for(int i=0;i<n;i++)cerr << a[i];
        return a;
    }
}
namespace sub2{
    int tr[30005];
    vector<int> a;
    void init(){
        memset(tr,0,sizeof tr);
    }
    std::vector<int> solve(int n){
        // freopen("text.txt","w",stdout);
        init();
        a.clear();
        a.resize(n);
        for(int i=0;i<n;i++){
            a[i]=-1;
        }
        int lt,rt;
        lt=rt=0;
        int now=1;
        a[lt]=0;
        while(rt!=n-1){
            for(int i=rt+1;i<n;i++){
                int x=query(lt,i);
                if(x!=now){
                    for(int j=i;j>=lt&&now<x;j--){
                        if(a[j]!=-1)continue;
                        a[j]=now;
                        now++;
                    }
                    rt=i;
                }
            }
            // cerr<<lt<<' '<<rt<<' '<<now<<'\n';
        }
        // for(int i=0;i<n;i++)cerr << a[i];
        return a;
    }
}
namespace sub3{
    int tr[30005],cnt;
    map<int,int> ma[30005];
    vector<int> a;
    void init(){cnt=0;
        memset(tr,0,sizeof tr);
    }
    int querry(int lt,int rt){
        if(ma[lt].count(rt))return ma[lt][rt];
        else {
            cnt++;
            // cerr << lt << ' ' << rt <<' '<<cnt<< '\n';
            return ma[lt][rt]=query(lt,rt);
        }
    }
    std::vector<int> solve(int n){
        init();
        a.clear();
        a.resize(n);
        for(int i=0;i<n;i++){
            a[i]=-1;
            ma[i].clear();
        }
        int lt=0,rt=n-1;
        int maxn=n-1,now=n-1;
        while(lt<rt){
            if(a[lt]==-1){
                querry(lt+1,rt);
                // cerr << lt << '\n';
                if(querry(lt+1,rt)==now){
                    a[lt]=maxn;
                    tr[maxn]=1;
                    maxn--;while(tr[maxn])maxn--;
                }else{
                    a[lt]=querry(lt+1,rt);
                    tr[a[lt]]=1;
                }
            }
            if(a[rt]==-1){
                querry(lt,rt-1);
                // cerr << rt << '\n';
                if(querry(lt,rt-1)==now){
                    a[rt]=maxn;
                    tr[maxn]=1;
                    maxn--;while(tr[maxn])maxn--;
                }else{
                    a[rt]=querry(lt,rt-1);
                    tr[a[rt]]=1;
                }
            }
            if(a[lt]>a[rt]){
                if(a[lt]<now)now=a[lt];
                lt++;
            }
            else {
                if(a[rt]<now)now=a[rt];
                rt--;
            }
            // cerr <<"Case:"<< lt << ' ' << rt << '\n';
            if(lt==rt)break;
            // now=querry(lt,rt);
        }
        // for(int i=0;i<n;i++)cerr << a[i] << ' ';
        // cerr<< '\n';
        return a;
    }
}
int subid;
void init(int c, int t){
    subid=c;
}
std::vector<int>perm(int n){
    return sub3::solve(n);
}