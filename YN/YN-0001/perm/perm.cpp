#include<bits/stdc++.h>
#include "perm.h"
#define INF 0x3f3f3f3f
typedef long long ll;
using namespace std;
const int N=4e4+4;
int C,T,res;
void init(int c,int t) {
    C=c,T=t;
    return;
}
int ansle[N],ansri[N],pla[N],pla0=-1;
#define mk make_pair
map<pair<int,int>,int> qres;
vector<int> ans,preans;
vector<int> perm(int n) {
    ans.clear(); preans.clear();
    ans=vector<int> (n,-1);
    for(int i=0;i<=n;i++) ansle[i]=ansri[i]=pla[i]=-1;
    pla0=-1;
    qres.clear();

    if(qres[mk(0,n-1)]!=0) assert(0);
    qres[mk(0,n-1)]=n;

    int mid=(n-1)>>1;
    ansle[mid]=query(0,mid); qres[mk(0,mid)]=ansle[mid];
    if(ansle[mid]) {
        for(int i=0;i<n;i++) {
            if(!qres[mk(i,n-1)]) qres[mk(i,n-1)]=query(i,n-1);
            ansri[i]=qres[mk(i,n-1)];
            if(!ansri[i]) {pla0=i-1; break;}
        } pla[0]=pla0,ans[pla0]=0; preans.push_back(0);
        for(int i=pla0;i>0;i--) {
            if(ansri[i]!=ansri[i-1]) ans[i-1]=ansri[i],pla[ansri[i]]=i-1,preans.push_back(ansri[i]);
        }

        int en=pla0,stpla_en=pla0,stpla_st=pla0;
        for(int i=0;i<preans.size();i++) {
            int st=pla[preans[i]]; int stpla__en=en,lrc=1;
            int limr=(i+1<preans.size())?preans[i+1]-1:n-1,liml=preans[i];
            for(int j=liml;j<=limr;j++) if(pla[j]==-1) lrc=0;
            if(lrc) continue;

            if(11<=C&&C<=12&&i>0&&abs(pla[preans[i]]-pla[preans[i-1]])<=1) {
                if(qres[mk(st+1,en)]==ans[st]) qres[mk(st,en)]=ans[st]+1;
                else qres[mk(st,en)]=qres[mk(st+1,en)];
            }

            while(en<n) {
                if(!qres[mk(st,en)]) res=query(st,en),qres[mk(st,en)]=res;

                if(en!=stpla__en&&qres[mk(st,en)]!=qres[mk(st,en-1)]&&pla[qres[mk(st,en-1)]]==-1) {
                    ans[en]=qres[mk(st,en-1)];
                    pla[ans[en]]=en;
                }
                if(qres[mk(st,en)]>limr) break;
                en++;
            }
            for(int j=liml;j<=limr;j++) {
                if(pla[j]!=-1) continue;
                while(stpla_st>=st&&ans[stpla_st]!=-1) stpla_st--;
                if(stpla_st>=st&&ans[stpla_st]==-1) ans[stpla_st]=j,pla[j]=stpla_st;
                if(pla[j]!=-1) continue;
                while(stpla_en<=en&&ans[stpla_en]!=-1) stpla_en++;
                if(stpla_en<=en&&ans[stpla_en]==-1) ans[stpla_en]=j,pla[j]=stpla_en;
            }
        }
            for(int j=0;j<n;j++) {
                if(pla[j]!=-1) continue;
                while(stpla_st>=0&&ans[stpla_st]!=-1) stpla_st--;
                if(stpla_st>=0&&ans[stpla_st]==-1) ans[stpla_st]=j,pla[j]=stpla_st;
                if(pla[j]!=-1) continue;
                while(stpla_en<n&&ans[stpla_en]!=-1) stpla_en++;
                if(stpla_en<n&&ans[stpla_en]==-1) ans[stpla_en]=j,pla[j]=stpla_en;
            }
    } else {
        for(int i=n-1;i>=0;i--) {
            if(!qres[mk(0,i)]) qres[mk(0,i)]=query(0,i);
            ansle[i]=qres[mk(0,i)];
            if(!ansle[i]) {pla0=i+1; break;}
        } pla[0]=pla0,ans[pla0]=0; preans.push_back(0);
        for(int i=pla0;i<n-1;i++) {
            if(ansle[i]!=ansle[i+1]) ans[i+1]=ansle[i],pla[ansle[i]]=i+1,preans.push_back(ansle[i]);
        }

        int en=pla0,stpla_en=pla0,stpla_st=pla0;
        for(int i=0;i<preans.size();i++) {
            int st=pla[preans[i]]; int stpla__en=en,lrc=1;
            int limr=(i+1<preans.size())?preans[i+1]-1:n-1,liml=preans[i];
            for(int j=liml;j<=limr;j++) if(pla[j]==-1) lrc=0;
            if(lrc) continue;

            //qres[mk(st,en)]=ans[st]+1;
            if(11<=C&&C<=12&&i>0&&abs(pla[preans[i]]-pla[preans[i-1]])<=1) {
                if(qres[mk(en,st-1)]==ans[st]) qres[mk(en,st)]=ans[st]+1;
                else qres[mk(en,st)]=qres[mk(en,st-1)];
            }

            while(en>=0) {
                if(!qres[mk(en,st)]) res=query(en,st),qres[mk(en,st)]=res;
                //cout<<en<<" "<<st<<" -> "<<qres[mk(en+1,st)]<<" "<<qres[mk(en,st)]<<endl;
                if(en!=stpla__en&&qres[mk(en,st)]!=qres[mk(en+1,st)]&&pla[qres[mk(en+1,st)]]==-1) {
                    ans[en]=qres[mk(en+1,st)];
                    pla[ans[en]]=en;
                }
                if(qres[mk(en,st)]>limr) break;
                en--;
            }
            for(int j=liml;j<=limr;j++) {
                if(pla[j]!=-1) continue;
                while(stpla_st<=st&&ans[stpla_st]!=-1) stpla_st++;
                if(stpla_st<=st&&ans[stpla_st]==-1) ans[stpla_st]=j,pla[j]=stpla_st;
                if(pla[j]!=-1) continue;
                while(stpla_en>=en&&ans[stpla_en]!=-1) stpla_en--;
                if(stpla_en>=en&&ans[stpla_en]==-1) ans[stpla_en]=j,pla[j]=stpla_en;

                //if(pla[j]==-1) assert(0);
            }
        }
            for(int j=0;j<n;j++) {
                if(pla[j]!=-1) continue;
                while(stpla_st<n&&ans[stpla_st]!=-1) stpla_st++;
                if(stpla_st<n&&ans[stpla_st]==-1) ans[stpla_st]=j,pla[j]=stpla_st;
                if(pla[j]!=-1) continue;
                while(stpla_en>=0&&ans[stpla_en]!=-1) stpla_en--;
                if(stpla_en>=0&&ans[stpla_en]==-1) ans[stpla_en]=j,pla[j]=stpla_en;

                //if(pla[j]==-1) assert(0);
            }
    }

    //for(auto x:ans) cout<<x<<" ";
    //cout<<endl;
    return ans;
}
//int main() {return 0;}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
