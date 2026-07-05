
#include "perm.h"


void init(int c, int t) {
    return;
}
int zw(int b,int n,int l,int r){
	if(l>=r)
	return r;
	int mid=(l+r)/2;int jl=query(l,mid);
	//cout<<b<<' '<<n<<' '<<l<<" "<<r<<endl;
	if(jl<=b){
		return zw(b,n,mid+1,r);
	}else{
		return zw(b,n,l,mid);
	}
}
std::vector<int> perm(int n) {
	int a[30005];
	int b[3];
	memset(a,0,sizeof(a));
	b[0]=zw(0,n,0,n);
	a[b[0]]=0;
	int l=b[0],r=b[0],q=1;
	while(l!=0||r!=n-1){
		//cout<<q<<' '<<l<<' '<<r<<endl;
		if(query(0,r)>q){
			l--;
			int ls=query(l,r);
			while(ls<=q){
				l--;
				ls=query(l,r);
			}
			a[l]=q;
			q++;
			int u=1;
			while(q<ls){
				if(a[u+l]==0&&u+l!=b[0])
				{
					a[u+l]=q;
					q++;
				}
				u++;
			}
		}
		else{
			r++;
			int ls=query(l,r);
			while(ls<=q){
				r++;
				ls=query(l,r);
			}
			a[r]=q;
			q++;
			int u=1;
			while(q<ls){
				if(a[r-u]==0&&r-u!=b[0])
				{
					a[r-u]=q;
					q++;
				}
				u++;
			}
		}
	}
	std::vector<int> sc;
	sc.clear();
	for(int i=0;i<n;i++){
	//	cout<<a[i]<<' ';
	sc.push_back(a[i]);
	}
    return sc;
}