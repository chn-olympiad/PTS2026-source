#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=30005;
typedef pair<int,int> pii;
int cc;
vector<pii> ned;
int n;
int vis[N];
vector<int> perm(int n){
    srand(114519);
    //cout<<"permnow\n";
    int l=0,r=n-1;
    if(cc<9||cc>10){
        while(l<r){
            int mid=l+r>>1;
            if(query(0,mid)) r=mid;
            else l=mid+1;
        }
    } 
    r=l;
    int x=1;
    vector<int> col;
    col.clear();
    for(int i=0;i<n;i++) col.push_back(-1);
    ned.clear();
    for(int i=0;i<n;i++) vis[i]=0;
    int cnt=0;
    vis[0]=1;
    //cout<<l<<" , "<<r<<endl;
    col[l]=0;
    while(x<n){
        //cout<<"x : "<<x<<endl;
        int tl=l,tr=r;
        while(1){
            //cout<<"run now!\n";
            int op=rand()%2;
            if(op){
                if(tl){
                    --tl;
                    int a=query(tl,r);
                    if(a>x){
                        col[tl]=x,vis[x]=1;
                        x=a;
                        ned.push_back(make_pair(tl+1,l-1));
                        l=tl;
                        break;
                    }
                }
                if(tr<n-1){
                    ++tr;
                    int a=query(l,tr);
                    if(a>x){
                        col[tr]=x,vis[x]=1;
                        x=a;
                        ned.push_back(make_pair(r+1,tr-1));
                        r=tr;
                        break;
                    }
                }
            }else{
                if(tr<n-1){
                    ++tr;
                    int a=query(l,tr);
                    if(a>x){
                        col[tr]=x,vis[x]=1;
                        x=a;
                        ned.push_back(make_pair(r+1,tr-1));
                        r=tr;
                        break;
                    }
                }
                if(tl){
                    --tl;
                    int a=query(tl,r);
                    if(a>x){
                        col[tl]=x,vis[x]=1;
                        x=a;
                        ned.push_back(make_pair(tl+1,l-1));
                        l=tl;
                        break;
                    }
                }
            }
        }
    }
    for(pii p:ned){
        for(int i=p.first;i<=p.second;i++){
            while(vis[cnt]) cnt++;
            col[i]=cnt;cnt++;
        }
    }
    //cout<<"col : ";for(int i=0;i<n;i++) cout<<col[i]<<" ";cout<<endl;
    return col;
}
void init(int c,int t){
    cc=c;
}