#include "perm.h"
#include<bits/stdc++.h>
#define pii pair<long long,long long>
#define mp make_pair
#define pb push_back
using namespace std;
void init(int c, int t);
std::vector<int> perm(int n);
int query(int l, int r);
void init(int c,int t){
}
int a[30005],v[30005],qz[30005],hz[30005],nxt[30005];
vector<pii>qwq;
vector<int> perm(int n){
    int mid=0;
    qwq.clear();
    for(int i=0;i<n;i++)a[i]=-1;
    hz[0]=n;
    while(mid+1<n){
        mid++;
        hz[mid]=query(mid,n-1);
        if(hz[mid]!=hz[mid-1]){
            a[mid-1]=hz[mid];
            if(hz[mid]==0)break;
        }
    }
    int rrr=mid-1;
    //cerr<<mid<<"???\n";
    mid=n-1;
    qz[mid]=n;
    while(mid-1>=0){
        mid--;
        if(mid+1!=rrr)qz[mid]=query(0,mid);
        else qz[mid]=0;
        if(qz[mid]!=qz[mid+1]){
            a[mid+1]=qz[mid];
            if(qz[mid]==0)break;
        }
    }
    //cerr<<mid<<"!!!\n";
    for(int i=0;i<n;i++){
        if(a[i]!=-1){
            qwq.pb(mp(a[i],i));
            //cerr<<i<<" "<<a[i]<<"***\n";
        }
    }
    sort(qwq.begin(),qwq.end());
    int l=qwq[0].second,r=qwq[0].second;
    queue<int>q;
    for(int i=1;i<qwq.size();i++){
        if(qwq[i].second<l){
            l--;
            while(l>qwq[i].second)q.push(l--);
        }else{
            r++;
            while(r<qwq[i].second)q.push(r++);
        }
        int t;
        if(i==qwq.size()-1){
            t=n;
        }else{
            if(qwq[i+1].second<l)t=hz[l];
            else t=qz[r];
        }
        for(int j=qwq[i].first+1;j<t;j++){
            //cout<<q.front()<<" "<<j<<"###\n";
            a[q.front()]=j;
            q.pop();
        }
    }
    vector<int>ans;
    for(int i=0;i<n;i++)ans.pb(a[i]);
    return ans;
}
