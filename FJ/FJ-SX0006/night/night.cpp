/*
首先我们有 8 分的暴力可以打。
然后还有送了 4 分。

你会发现，最终合到一起的在原序列上一定是连续的。
这意味着什么？意味着最终的形态一定是从 111000000000 变成了 (0000001)1(1000000)0000000 这种样子。
但是这个东西依然不够明显。因为你“中间”的元素的修改受到了限制。
我猜测他是区间 dp，但是这做法并不是很明显。

然后最左侧的那个 1 吃掉的数的个数是三的倍数。剩下部分就只能……还是三个三个地吃。
好像会 m=2 了。如果有 24 似乎也还行了。
*/
#include<bits/stdc++.h>
using namespace std;
int n,m;
int a[255],b[255];
int s[255],ss[255];

deque<int> dq;
int cur[255];
void Solve1(){
    scanf("%d %d",&n,&m);
    for (int i=1;i<=n;i++) scanf("%d",a+i), s[i]=(s[i-1]^a[i]);
    for (int i=1;i<=m;i++) scanf("%d",b+i);
    int D=n-m;
    for (int S=0;S<(1<<D);S++){
        for (int i=1;i<=n;i++) dq.push_back(a[i]);
        for (int i=0;i<D;i++){
            if ((S>>i)&1){
                int x,y; x=dq.back(); dq.pop_back(); y=dq.back(); dq.pop_back();
                dq.push_front(x^y);
            }else{
                int x,y; x=dq.front(); dq.pop_front(); y=dq.front(); dq.pop_front();
                dq.push_back(x^y);
            }
        }
        for (int i=1;i<=m;i++) cur[i]=dq.front(), dq.pop_front();
        bool flag=1;
        for (int i=1;i<=m;i++) 
            if (cur[i]!=b[i]) flag=0;
        if (flag){
            puts("Yes");
            for (int i=0;i<D;i++)
                printf("%d ",((S>>i)&1)+1); puts("");
            return ;
        }
    }
    return puts("No"), void();
}

int f[505][505][2];
void Init(){
    f[1][0][0]=1; f[0][1][1]=1;
    for (int s=2;s<=250;s++){
        for (int i=0;i<=s;i++){
            int j=s-i; 
            if (i>=2) f[i][j][0]|=f[i-2][j+1][0], f[i][j][1]|=f[i-2][j+1][1];
            if (j>=2) f[i][j][0]|=f[i+1][j-2][0], f[i][j][1]|=f[i+1][j-2][1];
        }
    }
    return ;
}
void pr(int x,int y,int f){
    if (!f){
        while (x-y<1) printf("2 "), x++,y-=2;
        while (x-y>1) printf("1 "), y++,x-=2;
        for (int i=x+y;i>1;i-=2) printf("1 2 ");
    }else{
        while (x-y<-1) printf("2 "), x++,y-=2;
        while (x-y>-1) printf("1 "), y++,x-=2;
        for (int i=x+y;i>1;i-=2) printf("2 1 ");
    }
    return ;
}

void Solve2(){
    scanf("%d %d",&n,&m);
    for (int i=1;i<=n;i++) scanf("%d",a+i), s[i]=(s[i-1]^a[i]);
    for (int i=1;i<=m;i++) scanf("%d",b+i);
    if (s[n]!=(b[1]^b[2])) return puts("No"), void();
    for (int i=1;i<=n;i++){
        for (int j=i;j<=n;j++){
            if ((s[i-1]^s[j])!=b[1]) continue;
            if (f[i-1][n-j][0]){
                if (f[0][j-i+1][0]){
                    puts("Yes");
                    pr(i-1,n-j,0); pr(0,j-i+1,0); puts("");
                    return ;
                }
            }else if (f[i-1][n-j][1]){
                if (f[j-i+1][0][0]){
                    puts("Yes");
                    pr(i-1,n-j,1); pr(j-i+1,0,0); puts("");
                    return ;
                }
            }
        }
    }
    for (int i=1;i<=n;i++){
        for (int j=i;j<=n;j++){
            if ((s[i-1]^s[j])!=b[2]) continue;
            if (f[i-1][n-j][0]){
                if (f[0][j-i+1][1]){
                    puts("Yes");
                    pr(i-1,n-j,0); pr(0,j-i+1,1); puts("");
                    return ;
                }
            }else if (f[i-1][n-j][1]){
                if (f[j-i+1][0][1]){
                    puts("Yes");
                    pr(i-1,n-j,1); pr(j-i+1,0,1); puts("");
                    return ;
                }
            }
        }
    }
    return puts("No"), void();
}

void Solve3(){
    scanf("%d %d",&n,&m);
    for (int i=1;i<=n;i++) scanf("%d",a+i), s[i]=(s[i-1]^a[i]);
    for (int i=1;i<=m;i++) scanf("%d",b+i);
    if (s[n]!=b[1]) return puts("No"), void();
    puts("Yes");
    while (n>1) printf("1 "), n--; puts("");
    return ;
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t; scanf("%d %d",&c,&t);
    Init();
    // for (int i=0;i<=10;i++){
    //     for (int j=0;j<=10;j++) printf("<%d,%d> ",f[i][j][0],f[i][j][1]);
    //     puts("");
    // }
    while (t--){
        if (c<=2) Solve1();
        else if (c==3) Solve3();
        else if (c<=6) Solve2();
    }
    return 0;
}
/*
0 2
6 2
1 2 3 4 5 6
3 4
6 2
1 2 3 4 5 6
3 2
*/