#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>
#include<bitset>
using namespace std;
const int N=400,K=3001,M=77,inf=4000;
char s[N];
int siz,link[N],last,a[N][2],len[N],q[N],d[N],dp1[K][N][2][M],dp4[N],dp5[N];
bool vis[N];
bitset<M>dp2[K][N][2];
bitset<K>dp3[200][N];
vector<int>ac;
void init()
{
    siz=1;
    link[0]=-1;
    last=0;
}
void work(char x)
{
    int cur,i,p,q,clone;
    cur=siz++;
    for (i=last;i>=0;i=link[i])
    {
        if (a[i][x-'0']) break;
        a[i][x-'0']=cur;
    }
    p=i;
    if (p<0) link[cur]=0;
    else
    {
        q=a[p][x-'0'];
        if (len[p]+1==len[q]) link[cur]=q;
        else
        {
            clone=siz++;
            link[clone]=link[q];
            for (i=0;i<2;i++) a[clone][i]=a[q][i];
            len[clone]=len[p]+1;
            for (i=p;i>=0;i=link[i])
            {
                if (a[i][x-'0']!=q) break;
                a[i][x-'0']=clone;
            }
            link[cur]=link[q]=clone;
        }
    }
    len[cur]=len[last]+1;
    last=cur;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stout);
    int c,T,n,k,i,b,u,j,l,m,ii,jj,ll,mm,x,y,ans,ans1,ans2,ans3;
    for (scanf("%d%d",&c,&T);T;T--)
    {
        scanf("%d%d%s",&n,&k,s);
        reverse(s,s+n);
        init();
        for (i=0;i<N;i++) a[i][0]=a[i][1]=0;
        for (i=0;i<n;i++) work(s[i]);
        for (i=0;i<siz;i++) vis[i]=0; 
        b=0;
        for (i=0;i<2;i++) if (a[0][i])
        {
            q[b++]=a[0][i];
            vis[a[0][i]]=1;
        }
        for (i=0;i<b;i++)
        {
            u=q[i];
            for (j=0;j<2;j++) if (a[u][j])
            {
                if (!vis[a[u][j]])
                {
                    q[b++]=a[u][j];
                    vis[a[u][j]]=1;
                }
            }
            else a[u][j]=a[link[u]][j];
        }
        for (i=0;i<siz;i++) vis[i]=0;
        for (i=last;i>=0;i=link[i]) vis[i]=1;
        for (i=0;i<siz;i++)
        {
            for (j=i;!vis[j];j=link[j]);
            d[i]=len[j];
        }
        for (i=0;i<siz;i++) for (j=0;j<2;j++) for (l=0;l<M;l++) dp1[k][i][j][l]=inf;
        for (i=0;i<siz;i++) dp1[k][i][1][0]=0;
        for (i=0;i<siz;i++) dp4[i]=inf;
        for (i=0;i<siz;i++) if (d[i]==n) dp4[i]=0;
        for (i=0;i<siz;i++) for (j=0;j<siz;j++)
        {
            if (dp4[i]>dp4[a[i][0]]+1)
            {
                dp4[i]=dp4[a[i][0]]+1;
                dp5[i]=0;
            }
            if (dp4[i]>dp4[a[i][1]]+1)
            {
                dp4[i]=dp4[a[i][1]]+1;
                dp5[i]=1;
            }
        }
        for (i=0;i<siz;i++) dp1[k][i][0][0]=dp4[i];
        for (i=k-1;i>=0;i--) for (j=0;j<siz;j++) for (l=0;l<2;l++) for (m=0;m<M;m++)
        {
            if (!m)
            {
                dp1[i][j][l][m]=inf;
                continue;
            }
            ii=i+m;
            jj=a[j][0];
            if (d[jj]==n) ll=1;
            else ll=l;
            mm=m;
            if (d[jj]<n&&s[n-d[jj]-1]=='1') mm--;
            else ii+=min(d[jj],n-1);
            if (ii<=k) x=dp1[ii][jj][ll][mm];
            else x=inf;
            ii=i+m;
            jj=a[j][1];
            if (d[jj]==n) ll=1;
            else ll=l;
            mm=m;
            if (d[jj]<n&&s[n-d[jj]-1]=='1') mm--;
            else ii+=min(d[jj],n-1);
            if (ii<=k) y=dp1[ii][jj][ll][mm];
            else y=inf;
            if (x<y)
            {
                dp1[i][j][l][m]=x+1;
                dp2[i][j][l][m]=0;
            }
            else
            {
                dp1[i][j][l][m]=y+1;
                dp2[i][j][l][m]=1;
            }
        }
        for (i=0;i<siz;i++) dp3[0][i].reset();
        dp3[0][0][0]=1;
        for (i=1;i<n;i++)
        {
            for (j=0;j<siz;j++) dp3[i][j].reset();
            for (j=0;j<siz;j++)
            {
                jj=a[j][0];
                if (d[jj]<i&&s[n-d[jj]-1]=='1') x=i;
                else x=min(d[jj],i);
                dp3[i][jj]|=dp3[i-1][j]<<x;
                jj=a[j][1];
                if (d[jj]<i&&s[n-d[jj]-1]=='1') x=i;
                else x=min(d[jj],i);
                dp3[i][jj]|=dp3[i-1][j]<<x;
            }
        }
        ans=inf;
        for (i=0;i<siz;i++) for (j=0;j<=k;j++) if (dp3[n-1][i][j]) for (l=0;l<M;l++) if (j+l*(n-1)<=k&&dp1[j+l*(n-1)][i][0][l]<ans)
        {
            ans=dp1[j+l*(n-1)][i][0][l];
            ans1=i;
            ans2=j;
            ans3=l;
        }
        if (ans==inf)
        {
            printf("Impossible\n");
            continue;
        }
        i=ans2+ans3*(n-1);
        j=ans1;
        l=0;
        m=ans3;
        for (ac.clear();i<k;)
        {
            ac.push_back(dp2[i][j][l][m]);
            ii=i+m;
            jj=a[j][dp2[i][j][l][m]];
            if (d[jj]==n) ll=1;
            else ll=l;
            mm=m;
            if (d[jj]<n&&s[n-d[jj]-1]=='1') mm--;
            else ii+=min(d[jj],n-1);
            i=ii;
            j=jj;
            l=ll;
            m=mm;
        }
        if (!l) for (;d[j]<n;j=a[j][dp5[j]]) ac.push_back(dp5[j]);
        ans=ac.size();
        for (i=ans-1;i>=0;i--) printf("%d",ac[i]);
        for (i=n-1;i;i--)
        {
            for (j=0;j<siz;j++)
        {
            jj=a[j][0];
            if (d[jj]<i&&s[n-d[jj]-1]=='1') x=i;
            else x=min(d[jj],i);
            if (jj==ans1&&x<=ans2&&dp3[i-1][j][ans2-x])
            {
                ans1=j;
                ans2-=x;
                printf("0");
                break;
            }
            jj=a[j][1];
            if (d[jj]<i&&s[d[jj]]=='1') x=i;
            else x=min(d[jj],i);
            if (jj==ans1&&x<=ans2&&dp3[i-1][j][ans2-x])
            {
                ans1=j;
                ans2-=x;
                printf("1");
                break;
            }
        }
        }
        printf("\n");
    }
    return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
/*
0 1
1 1
1
*/
/*
0 5
3 9
101
*/