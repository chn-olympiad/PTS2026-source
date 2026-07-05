#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int c,t,a[510][510],ans,sum[510],num,last,l,b[510],d[510],u,v,x,y;
int use[510];
void init(int c1, int t1) {
	c=c1;t=t1;
    return;
}
void delet(int q)
{
//	cout<<"%%%%"<<q<<endl;
	for(int i=q;i<l;i++)
	{
		b[i]=b[i+1];
		d[i]=d[i+1];
	}
	l--;
}
void starmap(int n, int m, int k, int p, std::vector<int> u1, std::vector<int> v1) {
	if(c>=5&&c<=7)
	{
		memset(a,0,sizeof(a));
		memset(sum,0,sizeof(sum));
		memset(b,0,sizeof(b));
		memset(d,0,sizeof(d));
		l=0;
		ans=0;
		for(int i=0;i<m;i++)
		{
			a[u1[i]][v1[i]]=1;
			a[v1[i]][u1[i]]=1;
			sum[u1[i]]++;
			sum[v1[i]]++;
		}
		for(int i=1;i<=n;i++)
		{
			if((n+sum[i])%2==0)
				ans++;
		}
		report(n*(n-1)/2-ans/2);
		for(int i=1;i<n;i++)
		{
			num=0;
			for(int j=i+1;j<=n;j++)
				if(!a[j][i])
				{
					if(!num)
					{
						num=1;
						last=j;
					}
					else
					{
						num=0;
						invert(std::vector<int>{i,last,j});
						a[last][j]=1-a[last][j];
						a[j][last]=1-a[j][last];
						a[i][j]=1-a[i][j];
						a[j][i]=1-a[j][i];
						a[i][last]=1-a[i][last];
						a[last][i]=1-a[last][i];
					}
				}
			if(num)
			{
				l++;
				b[l]=i;
				d[l]=last;
			}
		}
		for(int i=l;i>=1,l>=2;i--)
		{
			//std::cout<<l<<std::endl;
			//for(int j=1;j<=l;j++)
		//		cout<<b[j]<<" "<<d[j]<<endl;
		//cout<<endl;
			
			bool flag=0;
			memset(use,0,sizeof(use));
			for(int j=l;j>=1;j--)
			{
				if(use[b[j]])
				{
					flag=1;
					u=j;
					v=use[b[j]];
					break;
				}
				else
				{
					use[b[j]]=j;
				}
				if(use[d[j]])
				{
					flag=1;
					u=j;
					v=use[d[j]];
					break;
				}
				else
				{
					use[d[j]]=j;
				}
			}
			if(!flag)
				break;
	//		cout<<u<<" - "<<v<<endl;
			if(b[u]==d[v]||b[v]==d[u])
				swap(b[u],d[u]);
			if(d[u]==d[v])
			{
				swap(b[u],d[u]);
				swap(b[v],d[v]);
			}
			if(b[u]==b[v])
			{
			//	cout<<1<<b[u]<<" "<<d[u]<<" "<<d[v]<<std::endl;
				invert(std::vector<int>{b[u],d[u],d[v]});
				a[b[u]][d[v]]=1-a[b[u]][d[v]];
				a[d[v]][b[u]]=1-a[d[v]][b[u]];
				a[b[v]][d[u]]=1-a[b[v]][d[u]];
				a[d[u]][b[v]]=1-a[d[u]][b[v]];
				if(a[d[u]][d[v]])
				{
					a[d[u]][d[v]]=0;
					a[d[v]][d[u]]=0;
					b[u]=d[v];
					delet(v);
			//		cout<<"heyiwei"<<v<<endl;
		//			cout<<"$$$$$$$$$"<<endl;
		//			for(int j=1;j<=l;j++)
		//		cout<<b[j]<<" "<<d[j]<<endl;
		//	cout<<endl;
			
		//			cout<<"$$$$$$$$$"<<endl;
					
				}
				else
				{
					x=d[u];
					y=d[v];
					delet(u);
					delet(v-1);
					a[x][y]=1-a[x][y];
					a[y][x]=1-a[y][x];
					for(int i=1;i<=l;i++)
						if((b[i]==x&&d[i]==y)||(b[i]==y&&d[i]==x))
						{
							delet(i);
							break;
						}
				}
			}
			else
			{
		//		cout<<b[u]<<" "<<b[v]<<" "<<d[u]<<" "<<endl;
				invert(std::vector<int>{b[u],b[v],d[u]});
				a[b[u]][d[u]]=1-a[b[u]][d[u]];
				a[d[u]][b[u]]=1-a[d[u]][b[u]];
				a[b[v]][d[u]]=1-a[b[v]][d[u]];
				a[d[u]][b[v]]=1-a[d[u]][b[v]];
				if(a[b[u]][b[v]])
				{
					a[b[u]][b[v]]=0;
					a[b[v]][b[u]]=0;
					d[u]=b[v];
					delet(v);
				}
				else
				{
					x=b[u];
					y=b[v];
					delet(u);
					delet(v-1);
					a[x][y]=1-a[x][y];
					a[y][x]=1-a[y][x];
					for(int i=1;i<=l;i++)
						if((b[i]==x&&d[i]==y)||(b[i]==y&&d[i]==x))
						{
							delet(i);
							break;
						}
				}
			}
		//	cout<<"*****"<<endl;
		//	for(int j=1;j<=l;j++)
		//		cout<<b[j]<<" "<<d[j]<<endl;
		//	cout<<endl;
		//	cout<<"******"<<endl;
		}
	}
	else
		report(n*(n-1)/2);
}
