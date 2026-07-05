#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return;
}
const int N=30005;
struct Node{
    int pos,val;//位置,值
    bool operator <(const Node &e)const{
        return val<e.val;
    }
}D[N];
int cnt;set<int>X;
int A[N],B[N],C[N];vector<int>ans;
std::vector<int> perm(int n) {
    ans.clear();
    for(int i=1;i<=n;i++)C[i]=-1;
    cnt=0;
    int P0=1;
    A[1]=n,B[n]=n;//A->后缀,B->前缀
    for(int i=2;i<=n;i++){
        A[i]=query(i-1,n-1);
        if(A[i]==0)break;
        else P0++; 
    }
    
    C[P0]=0;
    for(int i=P0;i<n;i++){
        B[i]=query(0,i-1);
    }
    for(int i=P0+1;i<=n;i++){
        if(B[i]!=B[i-1]){
            D[++cnt]={i,B[i-1]};
        }
    }
    for(int i=P0-1;i;i--){
        if(A[i]!=A[i+1]){
            D[++cnt]={i,A[i+1]};
        }
    }
    sort(D+1,D+cnt+1);X.clear();
    for(int i=1;i<=cnt;i++)C[D[i].pos]=D[i].val;
    int L=P0,R=P0,lst=D[1].val;
    D[++cnt].val=n;
    for(int i=1;i<cnt;i++){
        if(D[i].pos<L){
            for(int j=D[i].pos+1;j<L;j++)if(C[j]==-1)X.insert(j);
            L=D[i].pos;
        }
        if(D[i].pos>R){
            for(int j=R+1;j<D[i].pos;j++)if(C[j]==-1)X.insert(j);
            R=D[i].pos;
        }
        lst++;
        for(int j=lst;j<D[i+1].val;j++){
            int x=*X.begin();X.erase(x);
            C[x]=j;
        }
        lst=D[i+1].val;
    }
    for(int i=1;i<=n;i++)ans.push_back(C[i]);
    return ans;
}
//谢幕,祝各位前程似锦