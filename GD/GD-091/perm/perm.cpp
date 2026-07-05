#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
int testid;
map<pair<int,int>,int>xw;
map<pair<int,int>,int>fd;
void init(int c,int t){
	testid=c;
}
int Query(int l,int r){
	auto it=make_pair(l,r);
	if(fd[it]!=0)return xw[it];
	fd[it]=1;
	//++ms;
	return xw[it]=query(l,r);
}
vector<int> perm(int n){
	int a[30005],id[15];
	xw.clear();
	fd.clear();
	bool used[30005];
	vector<int>ans(n);
	for(register int i=0;i<n;i+=4){
		ans[i]=a[i]=-1;
		used[i]=false;
		ans[i+1]=a[i+1]=-1;
		used[i+1]=false;
		ans[i+2]=a[i+2]=-1;
		used[i+2]=false;
		ans[i+3]=a[i+3]=-1;
		used[i+3]=false;
	}
	
	int l,r,mid;
	// make sure 0
	if(testid!=9&&testid!=10){
		l=0,r=n-1;
		while(l<r){
			int mid=(l+r)>>1;
			int res=Query(l,mid);
			
			if(res==0)l=mid+1;
			else r=mid;
		}
		a[l]=0;
		id[0]=l;
	}
	else{
		a[0]=0;
		id[0]=0;
	}
	//make sure 1
	// 0 left
	l=0,r=id[0]-1;
	used[0]=used[1]=true;
	bool con=false;
	if(l<=r){
		int res=Query(l,id[0]);
		
		if(res>1){
			while(l<r){
				mid=(l+r)>>1;
				if(Query(mid,id[0])>1){
					if(l!=mid)l=mid;
					else{
						if(Query(r,id[0])>1)l=r;
						else r=l;
						
					}
				}
				else r=mid-1;
			}
			a[l]=1;
			id[1]=l;
			con=true;
		}
	}
	//0 Right
	if(!con){
		l=id[0]+1,r=n-1;
		while(l<r){
			mid=(l+r)>>1;
			if(Query(id[0],mid)>1)r=mid;
			else l=mid+1;
			
		}
		a[l]=1;
		id[1]=l;
	}
	ans[id[0]]=0;ans[id[1]]=1;
	int L=min(id[0],id[1]),R=max(id[0],id[1]);
	int in01=Query(L,R),last=2;
	
	while(in01<n){
		//cout<<"now:"<<in01<<endl;
		for(int k=last,idx=L;k<in01;++idx){
			while(used[k])++k;
			if(a[idx]==-1){
				ans[idx]=a[idx]=k;
				used[k]=true;
			}
			while(used[k])++k;
			last=k;
		}	
		//left?
		l=0,r=L-1;
		int gx=in01;
		con=false;
		if(l<=r){
			int res=Query(l,R);
			
			if(res>gx){//Left!
				while(l<r){
					mid=(l+r)>>1;
					
					if(Query(mid,R)>gx){
						
						if(l!=mid)l=mid;
						else{
							if(Query(r,R)>gx)l=r;
							else r=l;
							
						}
					}
					else r=mid-1;
				}
				ans[l]=a[l]=gx;
				con=true;
				L=l;
			}
		}
		//Right
		if(!con){
			l=R+1,r=n-1;
			while(l<r){
				mid=(l+r)>>1;
				if(Query(L,mid)>gx)r=mid;
				else l=mid+1;
				
			}
			ans[l]=a[l]=gx;
			R=r;
		}
		used[gx]=true;
		in01=Query(L,R);
		
	}
	for(int k=last,idx=0;k<n&&idx<=n-1;++idx){
		while(used[k])++k;
		if(a[idx]==-1){
			ans[idx]=a[idx]=k;
			used[k]=true;
		}
		while(used[k])++k;
		last=k;
	}
	/*
	for(auto x:ans)cout<<x<<" ";
	cout<<endl<<ms<<endl;
	ms=0;
	*/
	return ans;
}

