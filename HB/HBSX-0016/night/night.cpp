#include<bits/stdc++.h>
using namespace std;
#define N 255

int n,m,A[N<<1],B[N],res[N],G[N];
deque<int>Q;

inline bool check(){//most of the ans may be "No"
    int valA=0,valB=0;
    for(int i=1;i<=n;i++) valA^=A[i];
    for(int i=1;i<=m;i++) valB^=B[i];
    if(valA!=valB) return 1;//xor is certain
    for(int i=0;i<30;i++){//check every bit
        int cntA=0,cntB=0;
        for(int j=1;j<=n;j++) cntA+=((A[j]>>i)&1);
        for(int j=1;j<=m;j++) cntB+=((B[j]>>i)&1);
        if(cntA<cntB) return 1;
    }
    return 0;
}

void subtaskBC(int Tcnt){
    while(Tcnt--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&A[i]);
        for(int i=1;i<=m;i++) scanf("%d",&B[i]);
        if(check()){puts("No");continue;}
    }
}

void subtask_m1(int Tcnt){
    while(Tcnt--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&A[i]);
        for(int i=1;i<=m;i++) scanf("%d",&B[i]);
        if(check()){puts("No");continue;}
        puts("Yes");
        for(int i=1;i<=n-m;i++) printf("1 ");
        puts("");
    }
}

inline bool get_ans(int l){
    Q.clear();
    for(int i=1;i<=m;i++){
        for(int j=1;j<=G[i];j++){
            Q.push_back(i);
        }
    }
    for(int i=1;i<l;i++){
        int u=Q.back();Q.pop_back();
        Q.push_front(u);
    }
    for(int i=1;i<=n-m;i++){
        if((*Q.begin())==(*(Q.begin()+1))){
            int u=*Q.begin();Q.pop_front(),Q.pop_front();
            Q.push_back(u);
        }
        else if((*(Q.end()-1))==(*(Q.end()-2))){
            int u=Q.back();Q.pop_back(),Q.pop_back();
            Q.push_front(u);
        }
    }
    if(Q.size()>m) return 0;
    for(int i=1;i<=m;i++){
        int u=Q.front();Q.pop_front();
        if(u!=i) return 0;
    }
    return 1;
}

inline bool work(){
    for(int i=1;i<=n;i++) A[i+n]=A[i];
    for(int l=1;l<=n;l++){
        int now=0,r=l,flag=1;
        for(int i=1,lst=l;i<=m;i++){
            while(r<n+l&&now!=B[i]){
                now^=A[r],r++;
            }
            if(lst!=r&&now==B[i]) now=0;
            else flag=0;
            G[i]=r-lst,lst=r;
        }
        if(r!=n+l) G[m]+=(n+l)-r;
        if(flag==1&&get_ans(l)) return 0;
    }
    return 1;
}

void subtaskE(int Tcnt){//I can't solve it
    while(Tcnt--){//I guess every number in B is from [l,r] in A(circle)
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&A[i]);
        for(int i=1;i<=m;i++) scanf("%d",&B[i]);
        if(check()){puts("No");continue;}
        if(work()){puts("No");continue;}
        puts("Yes");
        for(int i=1;i<=n-m;i++) printf("1 ");
        puts("");
    }
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int Tid,Tcnt;scanf("%d%d",&Tid,&Tcnt);
    if(Tid==3) subtask_m1(Tcnt);
    // else if(7<=Tid&&Tid<=16) subtaskBC(Tcnt);
    else subtaskE(Tcnt);
    return 0;
}