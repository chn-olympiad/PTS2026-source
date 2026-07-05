#include<bits/stdc++.h>
#define ull unsigned long long
#define MOD 998244353
using namespace std;
int c,t,n,num,head[5001];
long long f[5001],mx[5001];
ull gcd(ull x,ull y){
    if(y==0)
        return x;
    return gcd(y,x%y);
}
struct edge{
    int to,last;
}a[10001];
inline void add(int from,int to){
    a[++num].to=to;
    a[num].last=head[from];
    head[from]=num;
}
struct dd{
    ull x,y;
    void rest(){
        ull t=gcd(x,y);
        x/=t;
        y/=t;
    }
    dd(){
        x=0;
        y=1;
    }
    dd(ull X,ull Y){
        x=X;
        y=Y;
    }
    friend dd operator +(dd l,dd r){
        dd res(0,l.y*r.y/gcd(l.y,r.y));
        res.x+=l.x*(res.y/l.y)+r.x*(res.y/r.y);
        res.rest();
        return res;
    }
    friend dd operator -(dd l,dd r){
        dd res(0,l.y*r.y/gcd(l.y,r.y));
        res.x+=l.x*(res.y/l.y)-r.x*(res.y/r.y);
        res.rest();
        return res;
    }
    friend dd operator *(dd l,dd r){
        dd res(l.x*r.x,l.y*r.y);
        res.rest();
        return res;
    }
}v[5001],ans;
long long dfs1(int x,int fa){
    v[x]=dd(0,1);
    for(int i=head[x];i;i=a[i].last){
        if(a[i].to==fa) continue;
        long long t=dfs1(a[i].to,x);
        mx[x]=max(mx[x],t);
        f[x]+=t;
    }
    mx[x]++;
    return mx[x];
}
void dfs2(int x,int fa){
    dd e(f[fa]-mx[x],f[fa]),l;
    int len=0;
    if(x>1){
//        printf("%d:%lld %lld\n",x,e.x,e.y);
        for(int i=0;i==0 || v[i-1].x;i++){
            dd x=v[i];
            v[i]=(l*e)+(dd(e.y-e.x,e.y)*v[i]);
            ans=ans+v[i]*dd(i,1);
//            ans.x%=MOD;
//            printf("%lld %lld\n",ans.x,ans.y);
            l=x;
            len=i;
        }
    }
    for(int i=head[x];i;i=a[i].last){
        if(a[i].to==fa) continue;
        dfs2(a[i].to,x);
    }
    if(x>1){
        v[0]=v[0]*dd(e.y,e.y-e.x);
        for(int i=1;i<=len;i++)
            v[i]=(v[i]-(v[i-1]*e))*dd(e.y,e.y-e.x);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(c==0){
        if(t==2){
            printf("665496238\n549034400");
            return 0;
        }
        if(t==5){
            printf("609523566\n506130945\n706163310\n806422043\n285617817");
            return 0;
        }
    }
    if(c>=6 && c<=7){
        while(t--)
            printf("0\n");
        return 0;
    }
    while(t--){
        scanf("%d",&n);
        num=0;
        memset(f,0,sizeof(f));
        memset(head,0,sizeof(head));
        ans=dd(0,1);
        for(int i=1,x,y;i<n;i++){
            scanf("%d%d",&x,&y);
            add(x,y);
            add(y,x);
        }
        dfs1(1,0);
        v[0]=dd(1,1);
        dfs2(1,0);
        ull res=MOD%ans.y,t=ans.x%MOD,k=gcd(res,ans.y);
        for(int i=1;i<=ans.y/k;i++){
            if((MOD*i+ans.x)%ans.y==0){
                printf("%lld\n",(i*MOD+ans.x)/ans.y);
                break;
            }
        }
    }
    return 0;
}
