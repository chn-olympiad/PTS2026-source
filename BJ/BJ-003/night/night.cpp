/*
我已经在大样例 test 中获得了 100+100+0。

感觉真做不动了，心脏有点承受不住）））

1,2 指数暴力, 3,4,5,6 m<=2 直接做，写完这 24 分如果没什么新想法就该写拍子了

感觉 B 性质看起来值得一做？

我感觉我会这个题多项式复杂度了，大概就是 b 每个点按顺序匹配环 a 上的一段区间（且构成区间划分），然后记录些 01 状态表示些整除性之类的判据，这个做一做和正解复杂度应该差不多

但是我肯定写不出来了，就这样吧，把 m=2 写出来就摆
*/
#include<bits/stdc++.h>
using namespace std;
namespace Mortis{
namespace BF{//睦子米的 boyfriend 是我）小汤圆真下头。
int n,m,a[251],b[251];
int stk[251],tp;
deque<int>c;
bool dfs(){
    if(c.size()==m){
        for(int i=0;i<m;++i)if(c[i]!=b[i+1])return 0;
        return 1;
    }
    stk[tp++]=1;
    int x=c.front();c.pop_front();
    int y=c.front();c.pop_front();
    c.push_back(x^y);
    if(dfs())return 1;
    c.pop_back();c.push_front(y),c.push_front(x);
    stk[tp-1]=2;
    x=c.back();c.pop_back();
    y=c.back();c.pop_back();
    c.push_front(x^y);
    if(dfs())return 1;
    c.pop_front(),c.push_back(y),c.push_back(x);
    --tp;
    return 0;
}
void main(){
    scanf("%d%d",&n,&m);int s1=0,s2=0;
    for(int i=1;i<=n;++i)scanf("%d",a+i),s1^=a[i];
    for(int i=1;i<=m;++i)scanf("%d",b+i),s2^=b[i];
    if(s1!=s2){
        puts("No");
        return;
    }
    c.clear();for(int i=1;i<=n;++i)c.push_back(a[i]);
    tp=0;
    if(dfs()){
        puts("Yes");
        for(int i=0;i<tp;++i)printf("%d ",stk[i]);
        puts("");
    }else puts("No");
}
}
namespace RainStop{
int a[251],b[251];
bool f[251][251][251];
tuple<int,int,int>lst[251][251][251];
int op[251][251][251];
void init(){
    f[2][1][2]=1;
    for(int l=3;l<=250;++l){
        for(int i=1;i<=l;++i)
            for(int j=1;j<=l;++j){
                if(i<j){
                    if(i>1){
                        if(i>2){
                            if(f[l-1][i-2][j-2]){
                                f[l][i][j]=1;
                                lst[l][i][j]={l-1,i-2,j-2};
                                op[l][i][j]=1;
                            }
                        }
                    }else{
                        if(j>2){
                            if(f[l-1][l-1][j-2]){
                                f[l][i][j]=1;
                                lst[l][i][j]={l-1,l-1,j-2};
                                op[l][i][j]=1;
                            }
                        }
                    }
                    if(j<l){
                        if(j<l-1){
                            if(f[l-1][i+1][j+1]){
                                f[l][i][j]=1;
                                lst[l][i][j]={l-1,i+1,j+1};
                                op[l][i][j]=2;
                            }
                        }else{
                            if(f[l-1][i+1][1]){
                                f[l][i][j]=1;
                                lst[l][i][j]={l-1,i+1,1};
                                op[l][i][j]=2;
                            }
                        }
                    }
                }else if(i>j){
                    if(j==1){
                        if(i>2){
                            if(f[l-1][i-2][l-1]){
                                f[l][i][j]=1;
                                lst[l][i][j]={l-1,i-2,l-1};
                                op[l][i][j]=1;
                            }
                        }
                    }else{
                        if(j>2){
                            if(f[l-1][i-2][j-2]){
                                f[l][i][j]=1;
                                lst[l][i][j]={l-1,i-2,j-2};
                                op[l][i][j]=1;
                            }
                        }
                    }
                    if(i<l){
                        if(i<l-1){
                            if(f[l-1][i+1][j+1]){
                                f[l][i][j]=1;
                                lst[l][i][j]={l-1,i+1,j+1};
                                op[l][i][j]=2;
                            }
                        }else{
                            if(f[l-1][1][j+1]){
                                f[l][i][j]=1;
                                lst[l][i][j]={l-1,1,j+1};
                                op[l][i][j]=2;
                            }
                        }
                    }
                }
            }
    }
}
void main(){
    int n,m;
    scanf("%d%d",&n,&m);int s1=0,s2=0;
    for(int i=1;i<=n;++i)scanf("%d",a+i),s1^=a[i];
    for(int i=1;i<=m;++i)scanf("%d",b+i),s2^=b[i];
    if(s1!=s2){
        puts("No");
        return;
    }
    if(m==1){
        puts("Yes");
        for(int _=n-1;_--;)printf("1 ");
        puts("");
        return;
    }
    for(int i=1;i<=n;++i){
        int s=a[i];
        for(int j=i+1;j<=n;s^=a[j++])
            if(s==b[1]&&f[n][i][j]){
                puts("Yes");
                int l=n;
                for(;l>2;){
                    printf("%d ",op[l][i][j]);
                    auto [a,b,c]=lst[l][i][j];
                    l=a,i=b,j=c;
                }puts("");
                return;
            }
        for(int j=1;j<i;s^=a[j++])
            if(s==b[1]&&f[n][i][j]){
                puts("Yes");
                int l=n;
                for(;l>2;){
                    printf("%d ",op[l][i][j]);
                    auto [a,b,c]=lst[l][i][j];
                    l=a,i=b,j=c;
                }puts("");
                return;
            }
    }puts("No");
}
}
}
int main(){
    freopen("night.in","r",stdin),freopen("night.out","w",stdout);
    int c,t;scanf("%d%d",&c,&t);
    if(c<=2){
        for(;t--;Mortis::BF::main());
    }else if(c<=6){
        Mortis::RainStop::init();
        for(;t--;Mortis::RainStop::main());
    }
    return 0;
}