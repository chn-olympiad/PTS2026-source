#include<bits/stdc++.h>
using namespace std;
const int xn=255;
int cc,T,s,d,a[xn],b[xn],c[xn*3],l[xn];bool tl;
template<typename T>inline void read(T &n){
    T w=1;n=0;char ch=getchar();
    while(!isdigit(ch)&&ch!=EOF){if(ch=='-')w=-1;ch=getchar();}
    while(isdigit(ch)&&ch!=EOF)n=(n<<1)+(n<<3)+(ch&15),ch=getchar();
    n*=w;
}
void dfs(int x,int o,int i){
    if(x>s-d){
        bool t=1;
        for(int g=1;g<=d&&t;g++)if(b[g]!=c[o+g-1])t=0;
        if(t)tl=1;
        return;
    }
    l[x]=1;int e=c[o],r=c[o+1];
    c[i+1]=e^r,dfs(x+1,o+2,i+1);
    c[o]=e,c[o+1]=r;
    if(tl)return;
    l[x]=2;e=c[i],r=c[i-1];
    c[o-1]=e^r,dfs(x+1,o-1,i-2);
    c[i]=e,c[i-1]=r;
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    read(cc),read(T);
    while(T--){
        read(s),read(d);
        for(int g=1;g<=s;g++)read(a[g]);
        for(int g=1;g<=d;g++)read(b[g]);
        int k1=0,k2=0;for(int g=1;g<=s;g++)k1^=a[g];for(int g=1;g<=d;g++)k2^=b[g];
        if(k1!=k2){cout<<"No\n";continue;}
        if(d==1){
            cout<<"Yes\n";
            for(int g=1;g<=s-d;g++)cout<<"1 ";cout<<'\n';
            continue;
        }
        if(s<=16){
            for(int g=1;g<=s;g++)c[g+xn]=a[g];
            tl=0;
            dfs(1,1+xn,s+xn);
            if(!tl){cout<<"No\n";continue;}
            cout<<"Yes\n";
            for(int g=1;g<=s-d;g++)cout<<l[g]<<' ';cout<<'\n';
            continue;
        }
        if(d==2){
            c[0]=0;
            for(int g=1;g<=s;g++)c[g]=c[g-1]^a[g];bool t=0;
            for(int g=1;g<s;g++)for(int h=g;h<s;h++){
                if((h-g+1)%3==0)continue;int e=g-1,r=s-h;
                if((e-r)%3==0)continue;if(e==1&&r==1)continue;
                int k1=((r-e)%3+3)%3,k2=(h-g+1)%3;
                if(k1==k2&&(c[h]^c[g-1])==b[1]){
                    t=1;
                    cout<<"Yes\n";
                    for(int j=1;j<=e/2;j++)cout<<"1 ";
                    if(e)
                }
                if(k1!=k2&&(c[h]^c[g-1])==b[2])t=1;
            }
            if(t){
                cout<<"Yes\n";
                for(int g=1;g<=s-d;g++)cout<<"1 ";cout<<'\n';
            }
            else cout<<"No\n";
            continue;
        }
    }
    return 0;
}