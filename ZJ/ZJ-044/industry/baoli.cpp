#include<bits/stdc++.h>
using namespace std;
#define LD double
#define ve vector
#define pb push_back
const int xn=2e3+5,xm=1e5+5;const LD kd=0.1;
int cc,s,d,ax[xm],bx[xm*2],cx[xm*2],fa[xn],gn,an[xn][xn],de[xm],ft[20][xm];LD p1[xn],p2[xn];const LD eps=1e-3;
struct op{
    int cd[2];LD x;
}a[xn];
struct po{
    LD x;int y;
    po(const LD&aa=0,const int&bb=0):x(aa),y(bb){}
    bool operator<(const po&aa)const{return x>aa.x;}
}st[xn];
template<typename T>inline void read(T &n){
    T w=1;n=0;char ch=getchar();
    while(!isdigit(ch)&&ch!=EOF){if(ch=='-')w=-1;ch=getchar();}
    while(isdigit(ch)&&ch!=EOF)n=(n<<1)+(n<<3)+(ch&15),ch=getchar();
    n*=w;
}
bool abc(const LD&aa,const LD&bb){return aa>bb;}
bool ck(int x,int y){
    int o=0,i=0;
    for(int g=ax[x];g;g=bx[g])if(cx[g]!=fa[x])p1[++o]=a[cx[g]].x;
    for(int g=ax[y];g;g=bx[g])if(cx[g]!=fa[y])p2[++i]=a[cx[g]].x;
    sort(p1+1,p1+1+o,abc);
    sort(p2+1,p2+1+i,abc);
    for(int g=1;g<=min(o,i);g++)if(p1[g]>p2[g]+eps)return 1;else if(p1[g]+eps<p2[g])return 0;
    return o>i;
}
void in(int x){
    a[x].cd[0]=a[x].cd[1]=0;LD L=-1e10,R=1e10;
    if(!gn){gn=x,a[x].x=L+(R-L)*kd;}
    int kk=gn,kt=0;int ko=0;
    while(kk){
        kt=kk;bool t1=ck(x,kk),t2=ck(kk,x);
        if(!t1&&!t2){a[x].x=a[kk].x;return;}
        if(t1){
            L=a[kk].x;
            kk=a[kk].cd[1],ko=1;
        }
        else{
            R=a[kk].x;
            kk=a[kk].cd[0],ko=0;
        }
    }
    a[kt].cd[ko]=x,a[x].x=L+(R-L)*kd;
}
void dfs(int x,int y){
    for(int g=ax[x];g;g=bx[g])if(cx[g]!=y)fa[cx[g]]=x,dfs(cx[g],x);
    in(x);
}
int gw(int x,int y){
    if(x==gn){
        if(y==gn)return 1;return 2;
    }
    if(x==y)return 1;if(y==gn)return 2;return 3;
}
void dfs1(int x){
    for(int g=ax[x];g;g=bx[g])if(cx[g]!=ft[0][x])ft[0][cx[g]]=x,de[cx[g]]=de[x]+1,dfs1(cx[g]);
}
int lca(int x,int y){
    if(de[x]<de[y])swap(x,y);int t=19;
    while(t>=0){if(de[ft[t][x]]>=de[y])x=ft[t][x];t--;}
    if(x==y)return x;
    t=19;
    while(t>=0){
        if(ft[t][x]!=ft[t][y])x=ft[t][x],y=ft[t][y];
        t--;
    }
    return ft[0][x];
}
int dis(int x,int y){
    return de[x]+de[y]-2*de[lca(x,y)];
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    read(cc),read(s);
    for(int g=1;g<s;g++){
        int o,i;read(o),read(i);
        bx[g*2-1]=ax[o],ax[o]=g*2-1,cx[g*2-1]=i,bx[g*2]=ax[i],ax[i]=g*2,cx[g*2]=o;
    }
    if(cc==1){
        for(int g=1;g<=s;g++)if(!bx[ax[g]])gn=cx[ax[g]];
        read(d);
        while(d--){
            int o,i,o_,i_,p;read(o),read(i),read(o_),read(i_),read(p);
            ve<int>A,B;
            if(!o_)A.pb(o);else{
                A.pb(o);
                if(o!=i){
                    if(o!=gn&&i!=gn)A.pb(gn);
                    A.pb(i);
                }
            }
            if(!i_)B.pb(i);else{
                B.pb(o);
                if(o!=i){
                    if(o!=gn&&i!=gn)B.pb(gn);
                    B.pb(i);
                }
            }
            int kp=0;
            for(int g=0;g<A.size();g++)for(int h=0;h<B.size();h++)kp+=(gw(A[g],B[h])<=p);
            cout<<kp<<'\n';
        }
        exit(0);
    }
    if(cc==2){
        de[1]=1,dfs1(1);for(int g=1;g<20;g++)for(int h=1;h<=s;h++)ft[g][h]=ft[g-1][ft[g-1][h]];
        read(d);
        while(d--){
            int o,i,o_,i_,p;read(o),read(i),read(o_),read(i_),read(p);
            if(o_&&i_){
                cout<<dis(o,i)+1<<'\n';
            }
            else if(o_||i_)cout<<"1\n";
            else if(o==i)cout<<"1\n";else cout<<"0\n";
        }
        exit(0);
    }
    for(int v=1;v<=s;v++){
        fa[v]=gn=0,dfs(v,0);
        for(int g=1;g<=s;g++)st[g]=po(a[g].x,g);
        sort(st+1,st+1+s);
        int ko=0;
        for(int g=1;g<=s;g++){
            an[v][st[g].y]=ko+1;
            if(g<s&&st[g].x>st[g+1].x+eps)ko=g;
        }
    }
    read(d);
    while(d--){
        int o,i,o_,i_,p;read(o),read(i),read(o_),read(i_),read(p);
        cout<<(an[o][i]<=p)<<'\n';
    }
    return 0;
}