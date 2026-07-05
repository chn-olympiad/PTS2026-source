#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL N=202,K=3003,MAX=0x3f3f3f3f;
bool st;
LL n,k,c,T,a[N],seq[N],d[K][N],pre[K][N],pos[K][N];
char readc()
{
	char c;
	scanf("%c",&c);
	while(c=='\n'||c=='\r'||c==' ')scanf("%c",&c);
	return c;
}
LL min(LL x,LL y)
{
	if(x<y)return x;
	return y;
}
bool work(LL s,LL len)
{
	LL tt=s,ii=len,flag=0,tot=0;
	while(ii)
	{
		seq[ii]=tt&1;                                                                     
		ii--;
		tt>>=1;
	}
	for(int i=1;i<=len;i++)
	{
		bool same=1,low=1;
		for(int j=i;j<=len;j++)
		{
			LL tp=j-i+1;
			if(tp>n)
			{
				if(same)low=0;
				same=0;
				tot+=low;
			}
			else
			{
				if(seq[j]!=a[tp]&&same)
				{
					same=0;
					if(seq[j]<a[tp])low=1;
					else low=0;
				}
				if(same&&tp==n)flag=1;
				else if(same&&tp<n)tot++;
				else if(!same)
				{
					tot+=low;
				}
			}
//			cout<<i<<" "<<j<<" "<<seq[j]<<" "<<a[tp]<<" "<<" "<<tp<<" "<<low<<" "<<tot<<" "<<same<<endl;
		}
	}
//	cout<<"Code:"<<T<<" ";
//	for(int i=1;i<=len;i++)
//		{
//			printf("%lld",seq[i]);
//		}
//	printf("\n%lld\n",tot);
	if(flag&&tot==k)
	{
		for(int i=1;i<=len;i++)
		{
			printf("%lld",seq[i]);
		}
		printf("\n");
	}
	return flag&&tot==k;
}
bool ed;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	if(c>=1&&c<=3)
	{	
		while(T--)
		{
			scanf("%lld%lld",&n,&k);
			for(int i=1;i<=n;i++)
			{
				char c=readc();
				a[i]=c-'0';
			}
			bool w=0;
			for(int len=n+1;len<=15;len++)//!!!!
			{
				for(int s=0;s<(1<<len)-1;s++)
				{
					w=work(s,len);
					if(w)break;
				}
				if(w)break;
			}
			if(!w)
			printf("Impossible\n");		
		}
	}
	if(c>=4&&c<=6)
	{	
		while(T--)
		{
			//cout<<T<<":"<<endl;
				scanf("%lld%lld",&n,&k);
				for(int i=1;i<=n;i++)
				{
					char c=readc();
					a[i]=c-'0';
				}
				LL stat=n*(n+1)/2-1;
				if(stat>k)
				{
					printf("Impossible\n");	
					continue;	
				}	
			d[stat][n-1]=n;
			for(int i=stat;i<=k;i++)
			{
				LL mi=MAX,mip=0;
				for(int p=1;p<n;p++)
				{
					if(p==n-1)//,pre[i][p]=i-(n-1)pre[i][p]=i-min(p,n-1),
					{
						if(d[i-(n-1)][p])
						{
							d[i][p]=d[i-(n-1)][p]+1,pre[i][p]=i-(n-1),pos[i][p]=p;
							if(d[i][p]<mi)
							{
								mi=d[i][p];
								mip=p;
							}
						}
						if(d[i-min(p,n-1)][p-1]&&d[i-min(p,n-1)][p-1]<d[i][p])
						{
							d[i][p]=d[i-min(p,n-1)][p-1]+1,pos[i][p]=p-1;
							if(d[i][p]<mi)
							{
								mi=d[i][p];
								mip=p;
							}
						}
					}
					else
					{
						if(d[i-min(p,n-1)][p-1])
						{
							d[i][p]=d[i-min(p,n-1)][p-1]+1,pre[i][p]=i-min(p,n-1),pos[i][p]=p-1;
							if(d[i][p]<mi)
							{
								mi=d[i][p];
								mip=p;
							}
						}
					}			
					//cout<<T<<":"<<i<<" "<<p<<" "<<d[i][p]<<endl;
				}
				d[i][0]=mi+1;
				pre[i][0]=i;pos[i][0]=mip;
				//cout<<T<<":"<<i<<" "<<0<<" "<<d[i][0]<<" "<<pre[i][0]<<" "<<mip<<endl;
		}
			LL ans=MAX;
			LL pp=0;
			for(int i=stat;i<=k;i++)
			{
				if(d[i][0]&&d[k+stat-i][0]&&d[i][0]+d[k+stat-i][0]-2-n<ans)
				{
					ans=d[i][0]+d[k+stat-i][0]-2-n;
					pp=i;
				}
			}
			vector<LL>la,ra;
			LL l=pp,r=k+stat-pp;
			//la
			if(d[l][0]&&l!=stat)
			{
				LL cur=pre[l][0],cp=pos[l][0];
				LL tot=0;
				while((cur!=stat)&&(tot<d[l][0]-1))
				{
					tot++;
					//cout<<cur<<" l "<<cp<<endl;
					if(cp==0)la.push_back(1);
					else la.push_back(0);
					LL tc=pre[cur][cp],tp=pos[cur][cp];
					cur=tc,cp=tp;
				}
			}
			//ra;
			if(d[r][0]&&r!=stat)
			{
				LL cur=pre[r][0],cp=pos[r][0];
				LL tot=0;
				while((cur!=stat)&&(tot<d[r][0]-1))
				{
					tot++;
					//cout<<cur<<" r "<<cp<<endl;
					if(cp==0)ra.push_back(1);
					else ra.push_back(0);
					LL tc=pre[cur][cp],tp=pos[cur][cp];
					cur=tc,cp=tp;
				}
			}
			reverse(ra.begin(),ra.end());
			for(int i=0;i<int(la.size());i++)
			{
				printf("%lld",la[i]);
			}
			for(int i=1;i<=n;i++)printf("%lld",a[i]);
			for(int i=0;i<int(ra.size());i++)
			{
				printf("%lld",ra[i]);
			}
			printf("\n");
		}
	}
//	cout<<&st-&ed;
	return 0;
}
