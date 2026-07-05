
#include<iostream>
#include<cstdio>
using namespace std;
int c,t,n,k,b[300],s,s1;
char a[300];
bool flag;
bool check(int l,int r){
    for(int i=1;i<=(r-l+1);i++){
        if(i>n)return 0;
        if(a[i]-'0'<b[l+i-1])return 0;
        if(a[i]-'0'>b[l+i-1])return 1;
    }
    return r-l+1<n;
}
bool check1(int l,int r){
    if(r-l+1!=n)return 0;
    for(int i=1;i<=(r-l+1);i++){
        if(a[i]-'0'!=b[l+i-1])return 0;
    }
    return 1;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--){
        flag=0;
        scanf("%d%d%s",&n,&k,a+1);
        for(int i=1;i<=15;i++){
            for(int j=0;j<(1<<i);j++){
                for(int l=1;l<=i;l++)b[l]=(j>>(l-1))&1;
                s=s1=0;
                for(int l=1;l<=i;l++){
                    for(int r=l;r<=i;r++){
                        s+=check(l,r);
                        s1+=check1(l,r);
                    }
                }
                if(s==k&&s1){
                    for(int l=1;l<=i;l++)putchar('0'+b[l]);
                    putchar('\n');
                    flag=1;
                    break;
                }
            }
            if(flag)break;
        }
        if(!flag)printf("Impossible\n");
    }
    return 0;
}
/*
cd ~/FJ-SX0034/string
g++ -o string.o string.cpp -std=gnu++14 -O2 -static
./string.o
0 1
1 1
1
*/
/*#include<iostream>
#include<cstdio>
#include<queue>
#include<map>
using namespace std;
const int inf=1000000000;
int c,t,n,k,s0,s1,dp[5000000],x,tot,ans1[5000000],lans;
struct dat1{
    int i,j,k,b,op;
}d;
dat1 lst[5000000];
bool operator<(dat1 x,dat1 y){
    if(x.i!=y.i)return x.i<y.i;
    if(x.j!=y.j)return x.j<y.j;
    if(x.k!=y.k)return x.k<y.k;
    if(x.b!=y.b)return x.b<y.b;
    return x.op<y.op;
}
map<dat1,int>ma;
inline int W(dat1 x){
    if(ma.count(x))return ma[x];
    ma[x]=++tot;
    dp[tot]=inf;
    return tot;
}
struct node{
    dat1 d;
    int w;
}p,ans;
bool operator<(node x,node y){
    return x.w>y.w;
}
priority_queue<node>q;
char s[300];
void print(node x){
    cout<<x.d.i<<' '<<x.d.j<<' '<<x.d.k<<' '<<x.d.b<<' '<<x.d.op<<':'<<x.w<<endl;
}
int main(){
    scanf("%d%d",&c,&t);
    while(t--){
        scanf("%d%d%s",&n,&k,s+1);
        s0=s1=0;
        for(int i=1;i<=n;i++){
            if(s[i]=='0')s0++;
            else s1++;
        }
        if(n==1&&s0==1){
            printf("Impossible\n");
            continue;
        }
        ma.clear();
        d=dat1{0,0,0,0,0};
        dp[W(d)]=0;
        q.push(node{d,0});
        d=dat1{0,0,0,0,1};
        dp[W(d)]=0;
        q.push(node{d,0});
        ans.w=inf;
        while(!q.empty()){
            p=q.top();
            print(p);
            q.pop();
            if(p.d.b&&p.d.j==k){
                ans=p;
                break;
            }
            if(p.w!=dp[W(p.d)])continue;
            if(p.d.op==0){
                x=0;
                for(int i=1;i<=k+n;i++){
                    if(!s0){
                        if(i<s1)x+=p.w+1;
                        else if(i>=s1)x+=s1-1;
                    }
                    if(p.d.j+x>k)break;
                    d=dat1{p.d.i+1,p.d.j+x,i,p.d.b||!s0&&i>=s1,1};
                    if(dp[W(d)]<=p.w+i)continue;
                    dp[W(d)]=p.w+i;
                    lst[W(d)]=p.d;
                    q.push(node{d,p.w+i});
                }
            }
            else{
                for(int i=1;i<=k+n;i++){
                    if(i<s0)x+=i;
                    else if(i>s0)x+=p.w+1-(s1==0);
                    else{
                        x+=s0-(s1==0);
                        if(p.d.k<s1)x+=p.w+1-s0;
                        else if(p.d.k==s1)x+=p.w+1-s0-1;
                        else if(p.d.k>s1)x+=s1-1;
                    }
                    if(p.d.j+x>k)break;
                    d=dat1{p.d.i+1,p.d.j+x,i,p.d.b||p.d.k>=s1&&i>=s0,0};
                    if(dp[W(d)]<=p.w+i)continue;
                    dp[W(d)]=p.w+i;
                    lst[W(d)]=p.d;
                    q.push(node{d,p.w+i});
                }
            }
        }
        if(ans.w==inf){
            printf("Impossible\n");
            continue;
        }
        lans=0;
        for(dat1 i=p.d;i.i;i=lst[W(i)]){
            for(int j=1;j<=i.k;j++)ans1[++lans]=i.op^1;
        }
        for(int i=lans;i>=1;i--)putchar(ans1[i]+'0');
        putchar('\n');
    }
    return 0;
}*/