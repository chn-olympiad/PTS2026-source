#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,T,n,m,a[N],b[N],p[N][N],an,frq[N][N][N];
bool to[N][N],pp[N][N][N],qq[N][N][N],frt[N][N];
int ans[N];
void push(int x){ans[++an]=x;}
void pushT(int l,int r,int xr){
	while(l+r>1){
		if(frt[l][r]){
			push(1^xr);
			r-=2,l++;
		}
		else{
			push(0^xr);
			l-=2,r++;
		}
	}
}
void pushP(int l,int r,int k){
	pushT(r-l-k+2,0,1);
}
void pushQ(int l,int r,int k){
	while(k){
		pushT(0,frq[l][r][k],0);
		r-=frq[l][r][k],k--;
	}
}
bool solve(){
	for(int i=1;i<=n;i++)
		p[i][i]=a[i];
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			p[i][j]=p[i][j-1]^a[j];
	for(int i=0;i<=n;i++)
		pp[i+1][i][0]=qq[i+1][i][0]=1;
	for(int len=1;len<=n;len+=3){
		for(int l=1;l+len-1<=n;l++){
			int r=l+len-1;
			pp[l][r][1]=(p[l][r]==b[m]);
			//cout<<"pp"<<' '<<l<<' '<<r<<' '<<1<<':'<<pp[l][r][1]<<endl;
		}
	}
	for(int k=2;k<=m;k++){
		for(int len=k;len<=n;len+=3){
			for(int l=1;l+len-1<=n;l++){
				int r=l+len-1;
				pp[l][r][k]=(pp[l+1][r][k-1]&&a[l]==b[m-k+1]);
				//cout<<"pp"<<' '<<l<<' '<<r<<' '<<k<<':'<<pp[l][r][k]<<endl;
			}
		}
	}
	for(int k=1;k<=m;k++){
		for(int len=k*2;len<=n;len+=3){
			for(int l=1;l+len-1<=n;l++){
				int r=l+len-1;qq[l][r][k]=0;
				for(int i=r-1;i>=l;i-=3)
					if(qq[l][i-1][k-1]&&p[i][r]==b[k]){
						qq[l][r][k]=1;
						frq[l][r][k]=r-i+1;
						break;
					}
				//cout<<"qq"<<' '<<l<<' '<<r<<' '<<k<<':'<<qq[l][r][k]<<endl;
			}
		}
	}
	int xr=0;
	for(int l=1;l<=n;xr^=a[l],l++){
		int px=0;
		for(int r=n;r>=l+m-2;px^=a[r],r--){
			int len=r-l+1;
			if(to[l-1][n-r])
				for(int i=1;i<=m;i++){
					int len1=m-i,len2=(i-1)*2;
					//if(i==3&&l==2&&r==5)cout<<len1<<' '<<len2<<' '<<(xr^px)<<' '<<b[i]<<endl;
					if((xr^px)==b[i]&&(len1+len2)%3==len%3)
						for(int k=l+len1;k+len2<=r+1;k+=3)
							if(pp[l][k-1][len1]&&qq[k][r][i-1]){
								pushT(l-1,n-r,0);
								pushQ(k,r,i-1);
								pushP(l,k-1,len1);
								return 1;
							}
				}
		}
	}
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);an=0;
		for(int i=1;i<=n;i++)
			scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)
			scanf("%d",&b[i]);
		if(m==1){
			int s=0;
			for(int i=1;i<=n;i++)
				s^=a[i];
			if(s!=b[1])printf("No\n");
			else{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)
					printf("1 ");
				printf("\n");
			}
			continue;
		}
		to[1][0]=1;
		for(int len=2;len<=n;len++){
			for(int l=0;l<=len;l++){
				int r=len-l;
				if(l>1&&to[l-2][r+1])to[l][r]=1,frt[l][r]=0;
				else if(r>1&&to[l+1][r-2])to[l][r]=1,frt[l][r]=1;
				else to[l][r]=0;
			}
		}
		if(solve()){
			printf("Yes\n");
			for(int i=1;i<=an;i++)
				printf("%d ",ans[i]+1);
			printf("\n");
		}
		else{
//			cout<<"whjat\n";
			for(int i=1,j=n;i<j;i++,j--)
				swap(a[i],a[j]);
			for(int i=1,j=m;i<j;i++,j--)
				swap(b[i],b[j]);
//			for(int i=1;i<=n;i++)
//				cout<<a[i]<<' ';
//			cout<<endl;
//			for(int i=1;i<=m;i++)
//				cout<<b[i]<<' ';
//			cout<<endl;
			if(solve()){
				printf("Yes\n");
				for(int i=1;i<=an;i++)
					printf("%d ",ans[i]+1^3);
				printf("\n");
			}
			else printf("No\n");
		}
	}
	
	return 0;
} 
/*
0 5
5 3
2 3 4 5 6
6 1 1
*/
