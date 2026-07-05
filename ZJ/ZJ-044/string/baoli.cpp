#include<bits/stdc++.h>
using namespace std;
const int xn=2e2+5,inf=1e8;
int cc,T,s,d,a[xn],f,b[xn],dp[2][2005],pr[2][2005],rp[2][2005];char ch;bool tl;
template<typename T>inline void read(T &n){
    T w=1;n=0;char ch=getchar();
    while(!isdigit(ch)&&ch!=EOF){if(ch=='-')w=-1;ch=getchar();}
    while(isdigit(ch)&&ch!=EOF)n=(n<<1)+(n<<3)+(ch&15),ch=getchar();
    n*=w;
}
void dfs(int x){
    if(x>f){
        bool t=0;int kp=0;
        for(int g=1;g<=f;g++){
            for(int h=1;h<=f-g+1;h++)if(h<=s&&b[g+h-1]<a[h]){kp+=f-g+1-h+1;break;}else if(h<=s&&b[g+h-1]>a[h])break;
            else if(h==s){t=1;break;}else kp++;
        }
        if(t&&kp==d)tl=1;
        return;
    }
    b[x]=0,dfs(x+1);if(tl)return;b[x]=1,dfs(x+1);
}
int wp(int x){
    if(x<s)return x*(x+1)/2;
    return (x+x-s+2)*(s-1)/2;
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    read(cc),read(T);
    while(T--){
        read(s),read(d);
        for(int g=1;g<=s;g++){
            ch=getchar();while(ch!='0'&&ch!='1')ch=getchar();
            a[g]=ch&1;
        }
        if(cc>=1&&cc<=3){
            tl=0;
            for(int v=s;v<=15;v++){
                f=v,dfs(1);
                if(tl){
                    for(int g=1;g<=v;g++)cout<<b[g];cout<<'\n';
                    break;
                }
            }
            if(!tl)cout<<"Impossible\n";
            continue;
        }
        if(cc>=4&&cc<=6){
            for(int v=0;v<2;v++)for(int g=0;g<=d;g++)dp[v][g]=inf;
            dp[0][0]=0;
            for(int g=0;g<=d;g++)for(int h=1;g+wp(h)<=d;h++){
                int e=g+wp(h);
                for(int v=0;v<2;v++){
                    int v1=v|(h>=s);
                    if(dp[v][g]+h+1<dp[v1][e])dp[v1][e]=dp[v][g]+h+1,pr[v1][e]=h,rp[v1][e]=v;
                }
            }
            if(dp[1][d]>=inf){cout<<"Impossible\n";continue;}
            int k1=1,k2=d;bool t=0;
            while(k2){
                if(t)cout<<1;
                for(int g=1;g<=pr[k1][k2];g++)cout<<0;
                t=1;
                int e=rp[k1][k2],r=k2-wp(pr[k1][k2]);
                k1=e,k2=r;
            }
            cout<<'\n';
            continue;
        }
    }
    return 0;
}