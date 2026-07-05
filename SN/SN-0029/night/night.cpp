#include<bits/stdc++.h>
using namespace std;
long long c,T,n,m,a[10100],b[10100],ans[10100],anss,cnt;
long long t[100100],t1[100100],t2[100100];
void dfs(long long x)
{
	long long uuu;
	//for(int j=t2[0];j;j=t2[j]) cout<<t[j]<<' ';cout<<endl;cout<<t1[7]<<"t1[7]"<<endl;
	//cout<<"((((("<<x<<endl;
	//for(int i=0;i<=15;i++) cout<<t[i]<<' ';cout<<endl;
	//for(int i=0;i<=15;i++) cout<<t1[i]<<' ';cout<<endl;
	//for(int i=0;i<=15;i++) cout<<t2[i]<<' ';cout<<endl;
	if(anss==1) return;
	if(n-m==x)
	{
		anss=1;
		for(int i=1,j=t2[0];i<=m;i++,j=t2[j])
		{
			//cout<<t[j]<<' '<<b[i]<<endl;
			if(t[j]!=b[i])
			{
				anss=0;
				return;
			}
		}
		return;
	}
	ans[x]=1;
	cnt++;
	t2[t1[n+1]]=cnt;
	t[cnt]=t[t2[0]] xor t[t2[t2[0]]];
	t1[cnt]=t1[n+1];
	t2[cnt]=n+1;
	//cout<<t1[7]<<"t1[7]"<<endl;
	uuu=t2[0];
	t1[t2[t2[t2[0]]]]=0;///////////////
	t2[0]=t2[t2[t2[0]]];
	
	//cout<<t1[7]<<"t1[7]"<<endl;
	t1[n+1]=cnt;	
	dfs(x+1);
	t2[0]=uuu;
	t1[t2[t2[t2[0]]]]=t2[t2[0]];
	
	t1[n+1]=t1[cnt];
	t2[t1[cnt]]=n+1;
	t[cnt]=0;
	t1[cnt]=0;
	t2[cnt]=0;
	cnt--;
	//cout<<"((()))"<<x<<' '<<uuu<<endl;
	//for(int i=0;i<=15;i++) cout<<t[i]<<' ';cout<<endl;
	//for(int i=0;i<=15;i++) cout<<t1[i]<<' ';cout<<endl;
	//for(int i=0;i<=15;i++) cout<<t2[i]<<' ';cout<<endl;
	if(anss==1) return;
	ans[x]=2;
	cnt++;
	t[cnt]=t[t1[n+1]] xor t[t1[t1[n+1]]];
	t1[cnt]=0;
	t2[cnt]=t2[0];
	t1[t2[0]]=cnt;
	
	uuu=t1[n+1];
	t2[t1[t1[t1[n+1]]]]=n+1;
	t1[n+1]=t1[t1[t1[n+1]]];////////////////
	
	t2[0]=cnt;
	dfs(x+1);
	t1[n+1]=uuu;
	t2[t1[t1[t1[n+1]]]]=t1[t1[n+1]];
	
	t2[0]=t2[cnt];
	t1[t2[0]]=0;
	t[cnt]=0;
	t1[cnt]=0;
	t2[cnt]=0;
	cnt--;
	//cout<<"))))))"<<x<<' '<<uuu<<endl;
	//for(int i=0;i<=15;i++) cout<<t[i]<<' ';cout<<endl;
	//for(int i=0;i<=15;i++) cout<<t1[i]<<' ';cout<<endl;
	//for(int i=0;i<=15;i++) cout<<t2[i]<<' ';cout<<endl;
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;
		t[0]=0;
		t[n+1]=0;
		t1[0]=0;
		t2[0]=1;
		t1[n+1]=n;
		t2[n+1]=0;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			t[i]=a[i];
			t1[i]=i-1;
			t2[i]=i+1;
		}
		for(int i=1;i<=m;i++) cin>>b[i];
		anss=0;
		cnt=n+3;
		dfs(0);
		if(anss==1)
		{
			cout<<"Yes"<<endl;
			for(int i=0;i<n-m;i++) cout<<ans[i]<<' ';
			cout<<endl;
		}
		else cout<<"No"<<endl;
	}
	return 0;
}
