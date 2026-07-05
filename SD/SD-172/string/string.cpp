#include<bits/stdc++.h>
using namespace std;
const int N=205;
int c,t,n,k;
bool b[N],a[N],fn;
int lt;
void dfs(int n1,int n2,int m1,int m2){
	if(fn)return;
	if(n1==m1&&n2==m2){
	//	cout<<a[1]<<a[2]<<"????";
		//if(m1==1&&m2==0)a[1]=0,a[2]=1,a[3]=0,a[4]=1;
		int sum=0;
		int len=n+m1+m2;
		for(int i=1;i<=len;i++){
			bool qd=1;
			//
			for(int j=i;j<=len&&j-i+1<=n;j++){
				if((a[i]>b[j-i+1])&&qd)break;
				//cout<<i<<j<<" "<<a[i]<<b[j-i+1]<<" /";
				if(a[i]<b[j-i+1])qd=0;
				else if((j-i+1==n)&&qd)break;
				//if(i==1)cout<<">";
				sum++;
				//cout<<i<<j<<"?";
			}
		}
		//if(m1==1&&m2==0)cout<<sum<<"s";
		if(sum==k){
			fn=1;
			for(int i=1;i<=len;i++){
				cout<<a[i];
			}
			cout<<"\n";
		}
		return;
	}
	if(n1<m1){
		if(fn)return;
		a[n1+1]=0;
		dfs(n1+1,n2,m1,m2);
		if(fn)return;
		a[n1+1]=1;
		dfs(n1+1,n2,m1,m2);
	}
	else{
		if(fn)return;
		a[m1+n+n2+1]=0;
		//cout<<m1+n+n2+1<<"¡¢";
		dfs(n1,n2+1,m1,m2);
		if(fn)return;
		a[m1+n+n2+1]=1;
		dfs(n1,n2+1,m1,m2);
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			char ccc;
			cin>>ccc;
			b[i]=ccc-'0';
		}
		//cout<<b[2]<<"b";
		fn=0;
		for(int lll=n;lll<=20;lll++){
			for(int i=0;i<=lll-n;i++){
				int j=lll-n-i;
				//	cout<<"??";
				for(int ll=1;ll<=n;ll++){
					a[ll+i]=b[ll];
					//cout<<b[ll];
				}
				//cout<<i<<j<<" ";
				dfs(0,0,i,j);
			}
		}
		
		if(fn==0){
			cout<<"Impossible\n";
		}
	}
	return 0;
}
