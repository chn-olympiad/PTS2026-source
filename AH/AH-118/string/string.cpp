#include<bits/stdc++.h>
using namespace std;
int n,m,t,k,c[10005],l[10005],dp[10005];
string s;
int ts[1005],ans,maxn,js[1005];
int p(int x){
	if(x>ans) return 0;
	int pd=0,sum=0;
	for(int i=1;i+n-1<=x-1;i++){
		int pd1=0;
		for(int j=i;j<=n+i-1;j++){
		    if(ts[j]!=s[j-i]-'0'){
			    pd1=1; break;
			}
		}
        if(pd1==0) { 
			pd=1; break;
		}   
	}
	if(pd){
		string s1,s3;
		char s2;
		for(int i=1;i<=x-1;i++){
			s1="";
		    for(int j=i;j<=x-1;j++){
				s2=ts[j]+'0';
				s3=s2;
				s1=s1+s3;
				if(s1<s) sum++;
				else break;
			} 
	    }
    }
	if(sum==k&&x<ans){
		ans=x;
		for(int i=1;i<=x-1;i++)
		    js[i]=ts[i];
		return 0;
	}
    if(x==16) return 0;
    ts[x]=0; p(x+1);
    ts[x]=1; p(x+1);
    return 0;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>m>>t;
    while(t--){
		cin>>n>>k;
		cin>>s;
	    if(1<=m&&m<=3){
			ans=100; p(1); 
			if(ans==100) cout<<"Impossible";
			else {
				for(int i=1;i<ans;i++)
			        cout<<js[i];
			}
		}
	    if(4<=m&&m<=6){
			int a=n*(n+1)/2-1,b=0;
			for(int i=1;i<n;i++)
			    c[i]=i*(i+1)/2; 
			for(int i=n;c[i-1]<=k;i++){
			    c[i]=a+(i-n)*(n-1); b=i-1;
			}
			memset(dp,0x3f,sizeof(dp));
			dp[0]=0;
			for(int i=1;i<=k;i++)
			    for(int j=1;j<=b;j++)
			        if(i-c[j]>=0&&dp[i]>dp[i-c[j]]+j+1){
						l[i]=j;
			            dp[i]=dp[i-c[j]]+j+1;
					}
			if(k<a) cout<<"Impossible";
			else while(k){
			        for(int i=1;i<=l[k];i++)
			            cout<<0;
			        k-=c[l[k]];
			        if(k) cout<<1;
			    }
		}
		cout<<endl;
	}
    fclose(stdin); fclose(stdout);
    return 0;
}
