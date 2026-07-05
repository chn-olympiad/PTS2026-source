#include<cstdio>
#include<algorithm>
using namespace std;

const int nn=100005;
const int n2=nn<<1;
const int lognn=18;

void Make(int,int);
int frst[nn],nxt[n2],go[n2],tot;
int duu[nn];

void dfs1(int,int);
int dep[nn];
int fa[lognn][nn];
int suanLCA(int,int);

long long minn(long long,long long);
long long maxx(long long,long long);

int n;

void work05();
void dfs05a(int,int);
int a[2003][2003],ax[nn];
int len[nn];
bool cmpa(int,int);
short Bijiao(int,int);

//void work09();
//void dfs09a(int,int);
//struct Fres{int x,y};
//int Hebing1(int,int);
//int Hebing2(int,int);
//Fres Fenlie1(int,int);
//Fres Fenlie2(int,int);
//int t1[n2],lc1[n2],rc1[n2],siz1[n2],xn;
//int a[nn];
//int t2[nn],lc2[nn],rc2[nn];

void work01();
int solve1(int,int,int);

void work02();

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    int qc;
    scanf("%d",&qc);

    if(qc==2)
    {
        work02();
        return 0;
    }
    if(qc==1)
    {
        work01();
        return 0;
    }
    if(5<=qc&&qc<=8)
    {
        work05();
        return 0;
    }
//    if(3<=qc&&qc<=11)
//    {
//        work09();
//        return 0;
//    }
//    if(qc==3||qc==4)
//    {
//        work03();
//        return 0;
//    }

    return 0;
}

void work05()
{
    scanf("%d",&n);
    for(int i=1,x,y;i<n;i++)
    {
        scanf("%d%d",&x,&y);
        Make(x,y);
        Make(y,x);
        duu[x]++,duu[y]++;
    }

    int q;
    scanf("%d",&q);
    while(q--)
    {
        int x1,x2,x3,x4,x5;
        scanf("%d%d%d%d%d",&x1,&x2,&x3,&x4,&x5);
        dfs05a(x1,0);

        int res=1;
        for(int i=1;i<=n&&res<=x5;i++)
        {
            if(i!=x2&&Bijiao(i,x2)==1) res++;
        }

        printf("%d\n",res<=x5);

        for(int i=1;i<=n;i++)
        {
            while(ax[i]) a[i][ax[i]--]=0;
            len[i]=0;
        }
    }

    return;
}
void dfs05a(int u,int father)
{
    ax[u]=0,len[u]=0;
    for(int i=frst[u],v;i;i=nxt[i])
    {
        v=go[i];
        if(v==father) continue;
        dfs05a(v,u);
        if(n<=10) for(int j=1;j<=ax[v];j++) a[u][++ax[u]]=a[v][j];
        else if(ax[v])
        {
            a[u][++ax[u]]=a[v][1];
        }
        a[u][++ax[u]]=v;
        len[u]=maxx(len[u],len[v]);
    }
    len[u]++;
    if(ax[u]>1) sort(a[u]+1,a[u]+1+ax[u],cmpa);
    return;
}
bool cmpa(int x,int y)
{
    return (Bijiao(x,y)>1);
}
short Bijiao(int x,int y)
{
    if(x==y||!x||!y) puts("wrong");
    if(len[x]!=len[y])
    {
        if(len[x]>len[y]) return 1;
        return -1;
    }
    short res;
    for(int i=1;i<=ax[x]&&i<=ax[y];i++)
    {
        res=Bijiao(a[x][i],a[y][i]);
        if(res) return res;
    }
    if(ax[x]>ax[y]) return 1;
    if(ax[x]<ax[y]) return -1;
    return 0;
}

//void work09()
//{
//    scanf("%d",&n);
//    for(int i=1,x,y;i<n;i++)
//    {
//        scanf("%d%d",&x,&y);
//        Make(x,y);
//        Make(y,x);
//        duu[x]++,duu[y]++;
//    }
//
//    dfs09a(1,0);
//
//    return;
//}
//void dfs09a(int u,int father)
//{
//    for(int i=frst[u],v;i;i=nxt[i])
//    {
//        v=go[i];
//        if(v==father) continue;
//        dfs09a(v,u);
//        root[u]=Hebing2(root[u],v);
//    }
//
//    Fres jie1=Fenlie()
//
//    return;
//}
//struct Fres{int x,y};
//int Hebing1(int,int);
//int Hebing2(int,int);
//Fres Fenlie1(int,int);
//Fres Fenlie2(int,int);

void work01()
{
    scanf("%d",&n);
    for(int i=1,x,y;i<n;i++)
    {
        scanf("%d%d",&x,&y);
        Make(x,y);
        Make(y,x);
        duu[x]++,duu[y]++;
    }

    int root=0;
    for(int i=1;i<=n;i++)
    {
        if(duu[i]>1)
        {
            if(root) puts("wrong");
            root=i;
        }
    }

    int q;
    scanf("%d",&q);
    int jie1[3]={0,0,0},jie2[3]={0,0,0};
    while(q--)
    {
        int x1,x2,x3,x4,x5;
        scanf("%d%d%d%d%d",&x1,&x2,&x3,&x4,&x5);
        if(x1==x2) x3=0,x4=0;
        if(n==1){puts("1");continue;}
        if(n==2)
        {
            int ans=0;
            if(x3&&x4)
            {
                ans=2;
                if(x5!=1) ans+=2;
            }
            else if(x3||x4)
            {
                ans=1;
                if(x5!=1) ans++;
            }
            else
            {
                if(x3==x4||x5!=1) ans++;
            }
            printf("%d\n",ans);
            continue;
        }


        jie1[0]=x1;
        if(x3)
        {
            int p=0;
            if(x1!=root) jie1[++p]=root;
            if(x2!=root) jie1[++p]=x2;
        }
        jie2[0]=x2;
        if(x4)
        {
            int p=0;
            if(x2!=root) jie2[++p]=root;
            if(x1!=root) jie2[++p]=x1;
        }

        int ans=0;
        for(int i=0;i<3;i++) for(int j=0;j<3;j++)
        {
            if(jie1[i]&&jie2[j]) ans+=solve1(jie1[i],jie2[j],x5);
        }

        printf("%d\n",ans);

        jie1[0]=0,jie1[1]=0,jie1[2]=0;
        jie2[0]=0,jie2[1]=0,jie2[2]=0;
    }

    return;
}
int solve1(int x,int y,int z)
{
    if(x==y) return 1;
    if(duu[x]>1||duu[y]>1) return (z>1);
    return (z>2);
}

void work02()
{
    scanf("%d",&n);
    for(int i=1,x,y;i<n;i++)
    {
        scanf("%d%d",&x,&y);
        Make(x,y);
        Make(y,x);
        duu[x]++,duu[y]++;
    }

    dfs1(1,0);

    int q;
    scanf("%d",&q);

    while(q--)
    {
        int x1,x2,x3,x4,x5;
        scanf("%d%d%d%d%d",&x1,&x2,&x3,&x4,&x5);
        if(n==1){puts("1");continue;}

        int lca=suanLCA(x1,x2);
        int len=dep[x1]+dep[x2]-(dep[lca]<<1);

        int ans=0;
        if(x3&&x4) ans=len+1;
        else if(x3||x4)ans=1;

        printf("%d\n",ans);
    }

    return;
}

void Make(int x,int y)
{
    nxt[++tot]=frst[x];frst[x]=tot;go[tot]=y;
    return;
}

void dfs1(int u,int father)
{
    dep[u]=dep[fa[0][u]=father]+1;
    for(int i=1;i<lognn;i++) fa[i][u]=fa[i-1][fa[i-1][u]];
    for(int i=frst[u],v;i;i=nxt[i])
    {
        v=go[i];
        if(v==father) continue;
        dfs1(v,u);
    }
    return;
}
int suanLCA(int x,int y)
{
    if(dep[x]<dep[y]) x^=y^=x^=y;
    for(int i=lognn-1;i>=0;i--) if(dep[fa[i][x]]>=dep[y]) x=fa[i][x];
    if(x==y) return x;
    for(int i=lognn-1;i>=0;i--) if(fa[i][x]!=fa[i][y]) x=fa[i][x],y=fa[i][y];
    return fa[0][x];
}

long long minn(long long x,long long y)
{
    return (x<y?x:y);
}
long long maxx(long long x,long long y)
{
    return (x>y?x:y);
}
