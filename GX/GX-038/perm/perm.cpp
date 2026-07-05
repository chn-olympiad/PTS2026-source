#include "perm.h"
#include<vector>
//#include<iostream>
#include<queue>
#define MXN 60010
struct N{
    int l,r;
}g[MXN];
int cs,T;
std::vector<int>res;//cled
void init(int c, int t) {
    cs=c;T=t;
    return;
}
typedef std::pair<int,int>R;
R binl(int lf,int rf,int rt,int x){
    bool flag=0;
    int mx=1e9;
    while(lf!=rf){
        int mid=(lf+rf)/2+1,tp=query(mid,rt);
        if(tp>=x){
            lf=mid;flag=1;mx=std::min(mx,tp);
        }
        else rf=mid-1;
    }
    int tp=query(lf,rt);
    flag|=(tp>=x);
    mx=std::min(mx,tp);
    if(!flag)return (R){lf,-1};
    return {lf,mx};
}
R binr(int lf,int rf,int lt,int x){
    bool flag=0;
    int mx=1e9;
    while(lf!=rf){
        int mid=(lf+rf)/2,tp=query(lt,mid);
        if(tp>=x){
            rf=mid;flag=1;mx=std::min(mx,tp);
        }
        else lf=mid+1;
    }
    int tp=query(lt,rf);
    flag|=(tp>=x);
    mx=std::min(mx,tp);
    if(!flag)return (R){lf,-1};
    return {lf,mx};
}
std::vector<R>plc[MXN];//
std::priority_queue<R,std::vector<R>,std::greater<R> >q;//
std::vector<int> perm(int n) {
    res.clear();
    int ct=0;
    int nl,nr;
    for(nl=0;nl<n-1&&query(0,nl)==0;nl++)
        ;

    for(int i=0;i<n;i++)plc[i].clear();//
    nr=nl;
    g[0]=(N){nl,nr};
    int p=2;
    while(p<=n){
        R wl=binl(0,std::max(nl-1,0),nr,p);//mex>=p
        //res.push_back(wl.first);
        //res.push_back(wl.second);
        //if(p>30000){
         //   std::cout<<p<<'\n';
        //    return res;
        //}
        //if(res.size()>100)
//return res;        //if(p<=6){
        //    std::cout<<wl.first<<' '<<wl.second<<'\n';
        //}
        if(wl.second!=-1){
            g[p-1]={wl.first,wl.first};
            for(int i=p+1;i<=wl.second;i++){
                g[i-1]=(N){wl.first,nr};
            }
            p=wl.second+1;
            nl=wl.first;
        }
        else {
            R wr=binr(std::min(nr+1,n-1),n-1,nl,p);
            //return res;
            g[p-1]={wr.first,wr.first};
            for(int i=p+1;i<=wr.second;i++){
                g[i-1]=(N){nl,wr.first};
            }
            p=wr.second+1;
            nr=wr.first;
        }
        //debug

        //res.push_back(p);
        //if(res.size()==100)return res;
        /*if(p==5){
            std::cout<<nl<<' '<<nr<<'\n';
            ct++;
            if(ct>5)return res;
        }*/
    }
    //debug
    //return res;
    for(int i=0;i<n;i++){
        plc[g[i].l].push_back({g[i].r-g[i].l,i});
    }
    //return res;
    while(!q.empty())q.pop();//
    for(int i=0;i<n;i++){
        for(R a:plc[i])q.push(a);
        /*if(q.size()==0){
            std::cout<<"warr "<<i<<'\n';
            return res;
        }
        if(q.size()>n){
            std::cout<<"warrsz "<<i<<'\n';
            return res;
        }*/
        res.push_back(q.top().second);
        q.pop();

    }
    //std::cout<<"ww";
    return res;
}
