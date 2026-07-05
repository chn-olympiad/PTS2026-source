#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,T,n,m,a[N],b[N];

namespace Force {
deque<int>q;
vector<int>ans,op;
bool anss;
void dfs(int dep) {
    if(anss)return;
    if(dep>n-m) {
        //printf("%d\n",q.size());
        //for(int i=0;i<m;i++)printf("%d ",q[i]);
        //printf("\n");
        bool flg=1;
        for(int i=1;i<=m;i++)
            if(q[i-1]!=b[i])flg=0;
        if(flg&&!anss)ans=op,anss=1;
        return;
    }
    deque<int> tmp=q;
    int x=q.front();q.pop_front();
    int y=q.front();q.pop_front();
    q.push_back(x^y);
    op.push_back(1);
    dfs(dep+1);
    q=tmp,op.pop_back();
    x=q.back();q.pop_back();
    y=q.back();q.pop_back();
    q.push_front(x^y);
    op.push_back(2);
    dfs(dep+1);
    q=tmp,op.pop_back();
}
void solve() {
    scanf("%d%d",&n,&m);anss=0;
    q.clear();op.clear();
    for(int i=1;i<=n;i++)
        scanf("%d",&a[i]),q.push_back(a[i]);
    for(int i=1;i<=m;i++)
        scanf("%d",&b[i]);
    dfs(1);
    if(anss) {
        printf("Yes\n");
        for(auto v:ans)printf("%d ",v);
        printf("\n");
    } else printf("No\n");
}
int main() {
    while(T--)
        solve();
    return 0;
}
}


namespace Sub1 {
void solve() {
    int sum=0;
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)scanf("%d",&a[i]),sum^=a[i];
    for(int i=1;i<=m;i++)scanf("%d",&b[i]);
    if(sum!=b[1])printf("No");
    else {
        printf("Yes\n");
        for(int i=1;i<=n-m;i++)printf("1 ");
        printf("\n");
    }
}
int main() {
    while(T--)
        solve();
    return 0;
}
}


namespace Sub2 {

bool can[N][N];//can i j, le i, ri j
queue<pair<int,int> >q;
void init() {
    q.push({1,0});
    can[1][0]=1;
    while(q.size()) {
        auto u=q.front();q.pop();
        int x=u.first,y=u.second;
        if(x>0) {
            int nx=x-1,ny=y+2;
            if(!can[nx][ny]&&ny<N)q.push({nx,ny}),can[nx][ny]=1;
        }
        if(y>0) {
            int nx=x+2,ny=y-1;
            if(!can[nx][ny]&&nx<N)q.push({nx,ny}),can[nx][ny]=1;
        }
    }
}
int sum[N];
void getans(int l,int r) {
    while(l+r!=1){
        if(l>=2)printf("1 "),l-=2,r+=1;
        if(r>=2)printf("2 "),l+=1,r-=2;
    }
}
void solve() {
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)scanf("%d",&a[i]),sum[i]=sum[i-1]^a[i];
    for(int i=1;i<=m;i++)scanf("%d",&b[i]);
    for(int l=1;l<=n;l++) {
        for(int r=l;r<=n;r++) {
            int res=sum[r]^sum[l-1];
            if(res==b[1]&&can[n-r][l-1]&&can[r-l+1][0]) {
                printf("Yes\n");
                getans(l-1,n-r);
                getans(r-l+1,0);
                printf("\n\n");
                return;
            }
            if(res==b[2]&&can[l-1][n-r]&&can[r-l+1][0]) {
                printf("Yes\n");
                getans(l-1,n-r);
                getans(0,r-l+1);
                printf("\n");
                return;
            }
        }
    }
    printf("No\n");
}
int main() {
    init();
    while(T--)
        solve();
    return 0;
}
}

int main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&c,&T);
    if(c==1||c==2)return Force::main();
    if(c==3)return Sub1::main();
    if(c>=4&&c<=6)return Sub2::main();
    return 0;
}
