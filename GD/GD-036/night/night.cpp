#include<cstdio>
#include<cstdlib>
using namespace std;
const int N=1e6+10;
int id,T,n,m,a[N],b[N],c[N],tot,s[N],ans[N],anss;
bool bz=0;
bool ck(int l,int r)
{
    for(int i=l;i<=r;i++) if(b[i-l+1]!=a[i]) return 0;
    return 1;
}
void dg(int l,int r)
{
    if(r-l+1==m)
    {
        if(ck(l,r))
        {
            bz=1;
            for(int i=1;i<=n-m;i++) ans[i]=c[i];
            return;
        }
        return;
    }
    int nw1=a[l],nw2=a[l+1],lst=a[r+1];
    a[r+1]=nw1^nw2,c[++tot]=1,dg(l+2,r+1),c[tot--]=0;
    a[l]=nw1,a[l+1]=nw2,a[r+1]=lst;
    if(bz) return;
    nw1=a[r-1],nw2=a[r],lst=a[l-1];
    a[l-1]=nw1^nw2,c[++tot]=2,dg(l-1,r-2),c[tot--]=0;
    a[r-1]=nw1,a[r]=nw2,a[l-1]=lst;
}
int sss;
void wk()
{
	int l=n+1,r=n+n;
	for(int i=1;i<=n;i++) a[i+n]=a[i];
	for(int i=1;i<=anss;i++)
	{
		if(ans[i]==1) a[r+1]=a[l]^a[l+1],l+=2,r++;
		if(ans[i]==2) a[l-1]=a[r-1]^a[r],r-=2,l--;
	}
//	printf("%d\n",sss);
//	for(int i=l;i<=r;i++)
//	{
//		if(a[i]!=b[i-l+1]){printf("!!!");exit(0);}
//	}
//	for(int i=l;i<=r;i++) printf("%d ",a[i]);
//	printf("\n");
//	for(int i=1;i<=m;i++) printf("%d ",b[i]);
//	printf("\n");
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%d%d",&id,&T);
    while(T--)
    {
    	sss++;
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);
        anss=0;
        if(m==1)
        {
            int s=0;
            for(int i=1;i<=n;i++) s^=a[i];
            if(s==b[1])
            {
                printf("Yes\n");
                for(int i=1;i<n;i++) printf("1 "),ans[++anss]=1;
                printf("\n");
                wk();
            }
            else printf("No\n");
            continue;
        }
        if(m==2)
        {
            for(int i=1;i<=n;i++) s[i]=s[i-1]^a[i];
            bool bz1=0;
            for(int i=0;i<=n;i++)
            {
                for(int j=0;j<=n;j++)
                {
                    if(i+j<n&&(n-i-j)%3!=0&&(i+i+j-1)%3==(1^((n-i-j)%3==2))&&(j+i+j-1)%3==(0^((n-i-j)%3==2))&&(s[i]^s[n]^s[n-j])==b[1]&&s[n]==(b[1]^b[2]))
                    {
                        bz1=1;
                        printf("Yes\n");
                        int nw1=i,nw2=j;
                        for(int k=1;k<i+j;k++)
                        {
                            if(nw1>1) printf("1 "),nw1-=2,nw2++,ans[++anss]=1;
                            else printf("2 "),nw2-=2,nw1++,ans[++anss]=2;
                        }
                        int nw=(i+i+j-1)%3;
                        if(nw==1)
                        {
                        	nw1=0,nw2=n-i-j;
							for(int k=1;nw1+nw2>1;k++)
	                        {
	                            if(nw1>1) printf("1 "),nw1-=2,nw2++,ans[++anss]=1;
	                            else printf("2 "),nw2-=2,nw1++,ans[++anss]=2;
	                        }
						}
						else
						{
                        	nw1=n-i-j,nw2=0;
							for(int k=1;nw1+nw2>1;k++)
	                        {
	                            if(nw1>1) printf("1 "),nw1-=2,nw2++,ans[++anss]=1;
	                            else printf("2 "),nw2-=2,nw1++,ans[++anss]=2;
	                        }
						}
                        printf("\n");
                        break;
                    }
                    if(i+j<n&&(n-i-j)%3!=0&&(i+i+j-1)%3==(0^((n-i-j)%3==2))&&(j+i+j-1)%3==(1^((n-i-j)%3==2))&&(s[i]^s[n]^s[n-j])==b[2]&&s[n]==(b[1]^b[2]))
                    {
                        bz1=1;
                        printf("Yes\n");
                        int nw1=i,nw2=j;
                        for(int k=1;k<i+j;k++)
                        {
                            if(nw1>1) printf("1 "),nw1-=2,nw2++,ans[++anss]=1;
                            else printf("2 "),nw2-=2,nw1++,ans[++anss]=2;
                        }
                        int nw=(i+i+j-1)%3;
                        if(nw==1)
                        {
                        	nw1=0,nw2=n-i-j;
							for(int k=1;nw1+nw2>1;k++)
	                        {
	                            if(nw1>1) printf("1 "),nw1-=2,nw2++,ans[++anss]=1;
	                            else printf("2 "),nw2-=2,nw1++,ans[++anss]=2;
	                        }
						}
						else
						{
                        	nw1=n-i-j,nw2=0;
							for(int k=1;nw1+nw2>1;k++)
	                        {
	                            if(nw1>1) printf("1 "),nw1-=2,nw2++,ans[++anss]=1;
	                            else printf("2 "),nw2-=2,nw1++,ans[++anss]=2;
	                        }
						}
                        printf("\n");
                        break;
                    }
                }
                if(bz1){wk();break;}
            }
            if(!bz1) printf("No\n");
            continue;
        }
        else
        {
        	for(int i=1;i<=n;i++) a[i+n]=a[i];
            bz=0,dg(n+1,n+n);
            if(bz)
            {
                printf("Yes\n");
                for(int i=1;i<=n-m;i++) printf("%d ",ans[i]);
                printf("\n");
                anss=n-m,wk();
            }
            else printf("No\n");
        }
    }
}
