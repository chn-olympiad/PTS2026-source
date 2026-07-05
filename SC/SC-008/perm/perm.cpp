#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int id,T;
void init(int c, int t) {
    id=c,T=t;
    return;
}
const int maxn=1e5+10;
int arr[maxn];
bool vis[maxn];
unordered_map<int,int> s[maxn];

vector<int> get_da(int n){
    for(int i=0;i<n;i++) vis[i]=0;
    vector<int> res;
    for(int i=0;i<n;i++) if(arr[i]>=0) vis[arr[i]]=true;
    for(int i=0;i<n;i++) if(!vis[i]) res.push_back(i);
    int pos=0;
    vector<int> ans;
    for(int i=0;i<n;i++){
        if(arr[i]==-1) arr[i]=res[pos++];
        ans.push_back(arr[i]);
      //  fprintf(stderr,"%d ",arr[i]);
    }
  //  fprintf(stderr,"\n");
    return ans;
}

void try_insert(int &posl,int &posr,int l,int r,int pl,int pr){
    for(int i=pl;i<=pr;i++){
        int pos=-1;
        if(posr<r){
            while(posr<r&&arr[posr]!=-1) posr++;
            if(arr[posr]==-1) pos=posr;
        }
        if(posl>l){
            while(posl>l&&arr[posl]!=-1) posl--;
            if(arr[posl]==-1) pos=posl;
        }
        if(pos>=0) arr[pos]=i;
       // else fprintf(stderr,"qwq\n");
    }
   
}
std::vector<int> perm(int n) {
    int l=0,r=n-1;
    for(int i=0;i<n;i++) arr[i]=-1;
    while(l<r){
        int mid=(l+r)>>1;
        if(query(l,mid)>0) r=mid;
        else l=mid+1;
    }
   // fprintf(stderr,"%d\n",l);
    arr[l]=0;
    int pos=0,posl=l,posr=l;
    while(l!=0||r!=(n-1)){
        //fprintf(stderr,"%d %d %d %d %d\n",l,r,pos,posl,posr);
       // for(int i=0)
        if(l!=0&&query(0,r)>pos+1){
            int resl=0,resr=l;
            while(resl<resr){
                int mid=(resl+resr)>>1;
                //fprintf(stderr,"%d ",mid);
                int f=query(mid,r);
                if(f>pos+1) resl=mid+1;
                else resr=mid;
            }
            l=resl-1;
            int f=pos;
            arr[l]=f+1,pos=query(l,r)-1;
            try_insert(posl,posr,l,r,f+2,pos);
        }else{
            int resl=r+1,resr=n-1;
            while(resl<resr){
                int mid=(resl+resr)>>1;
                int f=query(l,mid);
                if(f>pos+1) resr=mid;
                else resl=mid+1;
            }
            r=resl;
            int f=pos;
            arr[r]=pos+1,pos=query(l,r)-1;
            try_insert(posl,posr,l,r,f+2,pos);
        }
    }
    return get_da(n);
}
