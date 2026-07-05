#include <bits/stdc++.h>
using namespace std;
const int N=255;

int T;
int n,m;
int a[N],b[N];
int pre[N],suf[N];

bool chk1(int la,int ra,int lb,int rb) {
    if(rb>m) return 0;
    if(la>ra+1 || lb>rb+1) return 0;
    if(ra-la+1!=rb-lb+1) return 0;
    for(int i=1;i<=ra-la+1;i++) if(a[la+i-1]!=b[lb+i-1]) return 0;
    return 1;
}

bool chk2(int la,int ra,int lb,int rb) {
    if(rb>m) return 0;
    if(la>ra+1 || lb>rb+1) return 0;
    if(lb>rb) return la>ra;
    for(int i=lb;i<=rb;i++) {
        if(la>ra) return 0;
        int r=la;
        int xr=a[la];
        while(r<=ra && (xr!=b[i] || (r-la+1)%3!=2)) xr^=a[++r];
        if(r>ra) return 0;
        la=r+1;
    }
    if((ra-la+1)%3) return 0;
    int xr=0;
    for(int i=la;i<=ra;i++) xr^=a[i];
    return xr==0;
}

bool chk4(int la,int ra,int lb,int rb) {
    if(rb>m) return 0;
    if(la>ra+1 || lb>rb+1) return 0;
    if(lb>rb) return la>ra;
    for(int i=lb;i<=rb;i++) {
        if(la>ra) return 0;
        int r=la;
        int xr=a[la];
        while(r<=ra && (xr!=b[i] || (r-la+1)%3!=1) || r-la+1<=1) xr^=a[++r];
        if(r>ra) return 0;
        la=r+1;
    }
    if((ra-la+1)%3) return 0;
    int xr=0;
    for(int i=la;i<=ra;i++) xr^=a[i];
    return xr==0;
}

vector<int> get2(int la,int ra,int lb,int rb) {
    if(lb>rb) return {};
    vector<int> res;
    for(int i=lb;i<=rb;i++) {
        int r=la;
        int xr=a[la];
        while(r<=ra && (xr!=b[i] || (r-la+1)%3!=2)) xr^=a[++r];
        res.push_back(r-la+1);
        la=r+1;
    }
    res.back()+=ra-la+1;
    return res;
}

vector<int> get4(int la,int ra,int lb,int rb) {
    if(lb>rb) return {};
    vector<int> res;
    for(int i=lb;i<=rb;i++) {
        int r=la;
        int xr=a[la];
        while(r<=ra && (xr!=b[i] || (r-la+1)%3!=1) || r-la+1<=1) xr^=a[++r];
        res.push_back(r-la+1);
        la=r+1;
    }
    res.back()+=ra-la+1;
    return res;
}

bool ff[N][N];
vector<int> opf[N][N];

void print(int l,int r,int op) {
    if(l+r==1) return ;
    if(l>1) {
        printf("%d ",1^op);
        return print(l-2,r+1,op);
    }
    if(r>1) {
        printf("%d ",2^op);
        return print(l+1,r-2,op);
    }
    assert(0);
}

void print4(vector<int> arr,int op) {
    for(int &x:arr) {
        int ncl=0,ncr=x;
        for(int y:opf[0][x]) {
            printf("%d ",y^op);
            if(y==1) ncl-=2,ncr++;
            else ncl++,ncr-=2;
        }
        x=ncl;
    }
    reverse(arr.begin(),arr.end());
    for(int x:arr) print(x,0,op);
}

bool solve(int op) {
    // printf("solve %d\n",op);
    pre[0]=suf[n+1]=0;
    for(int i=1;i<=n;i++) pre[i]=pre[i-1]^a[i];
    for(int i=n;i>=1;i--) suf[i]=suf[i+1]^a[i];
    for(int cl=0;cl<=n;cl++) for(int cr=0;cr<=n;cr++) {
        if((cl+1)%3!=(cr%3)) continue;
        for(int s=cl+1;s+cr<=n+1;s++) {
            for(int len1=0;s+len1-1+cr<=n;len1++) for(int c1=0;c1<=len1/4;c1++) if(chk4(s,s+len1-1,1,c1)) {
                for(int len2=0;s+len1+len2-1+cr<=n && (ff[cl][cr] || len2<1);len2++) for(int c2=0;c2<=len2/4;c2++) if(chk4(n-cr-len2+1,n-cr,c1+1+(n-cr-len2)-(s+len1)+1,c1+1+(n-cr-len2)-(s+len1)+c2)) {
                    if(chk1(s+len1,n-cr-len2,c1+1,c1+1+(n-cr-len2)-(s+len1))) {
                        int pb=c1+1+(n-cr-len2)-(s+len1)+c2+1;
                        if((pre[cl]^suf[n-cr+1])==b[pb]) {
                            if(chk2(cl+1,s-1,pb+1,m)) {
                                // printf("[%d,%d],%d, %d\n",cl,cr,s,len1);
                                printf("Yes\n");
                                vector<int> arr1=get4(s,s+len1-1,1,c1),arr2=get4(n-cr-len2+1,n-cr,c1+1+(n-cr-len2)-(s+len1)+1,c1+1+(n-cr-len2)-(s+len1)+c2);
                                vector<int> arrr=get2(cl+1,s-1,pb+1,m);
                                int ncl=cl,ncr=cr;
                                for(int x:opf[cl][cr]) {
                                    printf("%d ",x^op);
                                    if(x==1) ncl-=2,ncr++;
                                    else ncl++,ncr-=2;
                                }
                                print4(arr2,op);
                                print(ncl,ncr,op);
                                for(int x:arrr) print(x,0,op);
                                print4(arr1,op^3);
                                printf("\n");
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

int main() {
    freopen("data.in","r",stdin);
    freopen("my.out","w",stdout);
    scanf("%*d%d",&T);
    while(T--) {
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);
        for(int i=m+1;i<=n;i++) b[i]=-1;
        // printf("%d %d\n",n,m);
        // for(int i=1;i<=n;i++) printf("%d ",a[i]);printf("\n");
        // for(int i=1;i<=m;i++) printf("%d ",b[i]);printf("\n");
        int xr=0;
        for(int i=1;i<=n;i++) xr^=a[i];
        for(int i=1;i<=m;i++) xr^=b[i];
        if(xr) {
            printf("No\n");
            continue;
        }
        for(int len=2;len<=n;len++) {
            for(int i=0;i<=len;i++) {
                int j=len-i;
                if((i+1)%3!=j%3) continue;
                if(!j) {
                    ff[i][j]=1;
                    opf[i][j]={};
                    continue;
                }
                if(i>1 && ff[i-2][j+1]) {
                    ff[i][j]=1;
                    opf[i][j]=opf[i-2][j+1];
                    opf[i][j].insert(opf[i][j].begin(),1);
                    continue;
                }
                if(j>1 && ff[i+1][j-2]) {
                    opf[i][j]=opf[i+1][j-2];
                    opf[i][j].insert(opf[i][j].begin(),2);
                    ff[i][j]=1;
                }
            }
        }
        if(!solve(0)) {
            reverse(a+1,a+1+n);
            reverse(b+1,b+1+m);
            if(!solve(3)) {
                printf("No\n");
            }
        }
    }
    return 0;
}
