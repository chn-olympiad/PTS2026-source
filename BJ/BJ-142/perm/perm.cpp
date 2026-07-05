#include "perm.h"
#include <bits/stdc++.h>
#define fr(i,s,e) for(int i=s;i<=e;i++)
#define dfr(i,s,e) for(int i=s;i>=e;i--)
using namespace std;
int C;
void init(int c, int t) {
    C=c;
    return;
}
map<pair<int,int>,int> mem;
int nn;
int q(int l,int r){
    l=max(l,1),r=min(r,nn);
    l--,r--;
   // cout << l << " " << r << endl;
    if(mem.count({l,r}))return mem[{l,r}];
    return mem[{l,r}]=query(l,r);
}
const int N=3e4+10;
int mp[N];
bool vs[N];
std::vector<int> perm(int n) {
    nn=n;
    memset(mp,-1,sizeof mp);
    memset(vs,0,sizeof vs);
    mem.clear();
    int l=1,r=n,ans=-1;
    while(l<=r){
        int mid=(l+r)>>1;
        if(q(1,mid)==0)
            l=mid+1;
        else ans=mid,r=mid-1;
    }
    if(11<=C&&C<=12){
        int lps=ans,rps=ans,nv=1;
        mp[ans]=0;
        while(lps!=1&&rps!=n){
            if(q(lps-1,rps)==nv+1){
                lps--;
                mp[lps]=nv;
                nv++;
            }
            else{
                while(rps+1<=n&&q(lps-1,rps+1)==nv+1){
                    mp[++rps]=nv;
                    nv++;
                }
                if(rps==n+1)break;
                mp[--lps]=nv+1,mp[++rps]=nv;
                nv+=2;
            }
          //  cout <<lps << " " << rps << endl;
        }
        fr(i,1,n)if(mp[i]!=-1)vs[mp[i]]=1;
        int nl=ans-1,nr=ans+1;
        int ps=0;
        while(nl>=1||nr<=n){
            if(nl>=1&&mp[nl]==-1){
                while(vs[ps])ps++;
                vs[ps]=1,mp[nl]=ps;
            }
            if(nr<=n&&mp[nr]==-1){
                while(vs[ps])ps++;
                vs[ps]=1,mp[nr]=ps;
            }
            nl--,nr++;
        }
        vector<int> res;
        fr(i,1,n){
        //    cout << mp[i] << " ";
            res.push_back(mp[i]);
        }
        //cout << endl;
        return res;
    }
    int nl=ans,nr=ans,lasl=ans,lasr=ans,nv=1,rps=ans+1,lps=ans-1;
    mp[ans]=0;
    while(nl!=1||nr!=n){
        if(q(nl-1,nr+1)==nv){
            nl--,nr++;
            nl=max(nl,1),nr=min(nr,n);
            continue;
        }
        if(q(nl,nr+1)==nv){
            mp[nl-1]=nv;
            lasl=nl-1;
            int last=-1,pps=nl;
           // cout << q(nl-1,lasr) << " " << q(nl-1,nr+1) << endl;

                int pp=nv+1;
                while(pp< q(nl-1,lasr)){
                    if(mp[pps]!=-1)pps++;
                    else mp[pps++]=pp++;
                }

            while(lasr<=min(n,nr+1)){
                if(last!=-1&&last!=q(nl-1,lasr)){
                    int pp=last+1;
                    while(pp<q(nl-1,lasr)&&rps<lasr){
                        if(mp[rps]!=-1)rps++;
                        else mp[rps++]=pp++;
                    }
                    while(pp<q(nl-1,lasr)){
                        if(mp[pps]!=-1)pps++;
                        else mp[pps++]=pp++;
                    }
                  //  assert(pp>=q(nl-1,lasr));
                    mp[lasr]=last;
                }
                if(q(nl-1,lasr)==q(nl-1,nr+1))
                    break;
                last=q(nl-1,lasr);
                lasr++;
            }
            //vec.push_back({{nl-1,nr+1},q(nl-1,nr+1)});
            nv=q(nl-1,nr+1);
            nl--,nr++;
            nl=max(nl,1),nr=min(nr,n);
        }
        else{
            mp[nr+1]=nv;
            lasr=nr+1;
            int last=-1,pps=nr;
                int pp=nv+1;
                while(pp<q(lasl,nr+1)){
                    if(mp[pps]!=-1)pps--;
                    else mp[pps--]=pp++;
                }
            while(lasl>=max(1,nl-1)){
                if(last!=-1&&last!=q(lasl,nr+1)){
                    int pp=last+1;
                    while(pp<q(lasl,nr+1)&&lps>lasl){
                        if(mp[lps]!=-1)lps--;
                        else mp[lps--]=pp++;
                    }
                    while(pp<q(lasl,nr+1)){
                        if(mp[pps]!=-1)pps--;
                        else mp[pps--]=pp++;
                    }
                //    assert(pp>=q(lasl,nr+1));
                    mp[lasl]=last;
                }
                if(q(lasl,nr+1)==q(nl-1,nr+1))break;
                last=q(lasl,nr+1);
                lasl--;
            }
            //vec.push_back({{nl-1,nr+1},q(nl-1,nr+1)});
            nv=q(nl-1,nr+1);
            nl--,nr++;
            nl=max(nl,1),nr=min(nr,n);
        }
       // cout << nl << " " << nr << endl;
       // fr(i,1,n)cout << mp[i] << " ";
       // cout << endl;
    }
    int last=-1;
    /*if(nr!=n){
        lasr=nr;
        while(lasr<=n){
            if(last!=-1&&last!=q(1,lasr)){
                int pp=last+1;
                while(pp<q(1,lasr)&&rps<lasr){
                    if(mp[rps]!=-1)rps++;
                    else mp[rps++]=pp++;
                }
                while(pp<q(1,lasr)&&lps){
                    if(mp[lps]!=-1)lps--;
                    else mp[lps--]=pp++;
                }
               // assert(pp>=q(1,lasr));
                mp[lasr]=last;
            }
            last=q(1,lasr);
            lasr++;
        }
    }
    else if(nl!=1){
        lasl=nl;
        while(lasl){
            if(last!=-1&&last!=q(lasl,n)){
                int pp=last+1;
                while(pp<q(lasl,n)&&rps<=n){
                    if(mp[rps]!=-1)rps++;
                    else mp[rps++]=pp++;
                }
                while(pp<q(lasl,n)&&lps>lasl){
                    if(mp[lps]!=-1)lps--;
                    else mp[lps--]=pp++;
                }
              //  assert(pp>=q(lasl,n));
                mp[lasl]=last;
            }
            last=q(lasl,n);
            lasl--;
        }
    }*/
    fr(i,1,n)if(mp[i]!=-1)vs[mp[i]]=1;
    nl=ans-1,nr=ans+1;
    int ps=n-1;
    while(nl>=1||nr<=n){
        if(nl>=1&&mp[nl]==-1){
            while(vs[ps])ps--;
            vs[ps]=1,mp[nl]=ps;
        }
        if(nr<=n&&mp[nr]==-1){
            while(vs[ps])ps--;
            vs[ps]=1,mp[nr]=ps;
        }
        nl--,nr++;
    }
    vector<int> res;
    fr(i,1,n){
     //   cout << mp[i] << " ";
        res.push_back(mp[i]);
    }
    //cout << endl;
    return res;

}
