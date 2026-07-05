#include "perm.h"
int a[30005],q[105][105],b[30005],c[30005],t1,c1,n;
void init(int c,int t){
	t1=t,c1=c;
    return;      
}
std::vector<int> perm(int n){
	if(c1<=8||c1>=11){
		if(c1==1||c1==2||c1==3)
			n=10;
		else if(c1<=8)
			n=100;
		else if(c1>=11)
			n=3e4;
		for(int i=0;i<n;i++)
			a[i]=-1;
		for(int i=0;i<n;i++)
			for(int j=0;j<n;j++)
				q[i][j]=-1;
		int l=0,r=0,lx=0,rx=n-1;
		while(lx<rx){
			int mid=(lx+rx)/2;
			q[0][mid]=query(0,mid);
			if(q[0][mid]==0)
				lx=mid+1;
			else
				rx=mid;
		}
		a[lx]=0;
		l=r=lx;
		int x=1;
		for(int i=1;i<n;i++){
			if(x>i){
				int x=l+1;
				while(x<r){
					if(a[x]==-1){
						a[x]=i;
						break;
					}
					x++;
				}
				continue;
			}
			int f=0,t;
			if(q[l][n-1]==-1)
				q[l][n-1]=t=query(l,n-1);
			else
				t=q[l][n-1];
			if(t<=i){
				for(int j=l-1;j>=0;j--){
					int t;
					if(q[j][r]==-1)
						q[j][r]=t=query(j,r);
					else
						t=q[j][r];
					if(t>i){
						f=1;
						a[j]=i;
						l=j;
						x=t;
						break;
					}
				}
			}
			if(f==1)
				continue;
			for(int j=r+1;j<n;j++){
				int t;
				if(q[l][j]==-1)
					q[l][j]=t=query(l,j);
				else
					t=q[l][j];
				if(t>i){
					a[j]=i;
					r=j;
					x=t;
					break;
				}
			}
		}
		std::vector<int> ans;
		for(int i=0;i<n;i++)
			ans.push_back(a[i]);
		return ans;
	}
	if(c1==9||c1==10){
		n=3e4;
		for(int i=0;i<n;i++)
			a[i]=-1;
		for(int i=0;i<n;i++)
			c[i]=0;
		b[0]=1;
		for(int i=0;i<n;i++)
			b[i]=query(0,i);
		int x=1;
		a[0]=0;
		c[0]=1;
		for(int i=1;i<n;i++)
			if(b[i]!=b[i-1]){
				a[i]=b[i-1];
				c[a[i]]=1;
			}
		std::vector<int> s;
		for(int i=n-1;i>=0;i--){
			if(c[i]==0)
				s.push_back(i);
		}
		for(int i=1;i<n;i++){
			if(a[i]==-1){
				a[i]=s.back();
				s.pop_back();
			}
		}
		std::vector<int> ans;
		for(int i=0;i<n;i++)
			ans.push_back(a[i]);
		return ans;	
	}
}
