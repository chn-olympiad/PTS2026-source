//GZ-022 北京师范大学贵阳附属中学 罗思妤 
#include <bits/stdc++.h>
using namespace std;
int C,T,n,k,cnt,sum;
string s,mi,a;
void dfs (string x,int y,int z){
	if (z==k){
		if (mi==s || mi.size()>y){
			mi=x;
		}else if (mi.size()==y){
			mi=min(mi,x);
		}
		return ;
	}else if (z>k){
		return ;
	}
	for (int j=1;j<=4;j++){
		if (j==1){
			a="0",sum=1;
			if (s[0]==1){
				sum=y+1;
				a+=x;
			}else{
				for (int i=0;i<y;i++){
					a=a+x[i];
					if (a<s){
						sum++;
					}
					if (sum+z>k){
						continue;
					}
				}
			}
			dfs (a,y+1,z+sum);
		}else if (j==2){
			a="1",sum=1;
			for (int i=0;i<y;i++){
				a=a+x[i];
				if (a<s){
					sum++;
				}
				if (sum+z>k){
					continue;
				}
			}
			dfs (a,y+1,z+sum);
		}else if (j==3){
			a="0",sum=1;
			for (int i=y-1;i>=0;i--){
				a=x[i]+a;
				if (a<s){
					sum++;
				}
				if (sum+z>k){
					continue;
				}
			}
			dfs (a,y+1,z+sum);
		}else{
			a="1",sum=1;
			for (int i=y-1;i>=0;i--){
				a=x[i]+a;
				if (a<s){
					sum++;
				}
				if (sum+z>k){
					continue;
				}
			}
			dfs (a,y+1,z+sum);
		}
	}
	return ;
}
int main(){
	freopen ("string.in","r",stdin);
	freopen ("string.out","w",stdout);
	scanf ("%d%d",&C,&T);
	while (T--){
		scanf ("%d%d",&n,&k);
		cin >>s;
		if (s=="0"){
			printf ("Impossible\n");
			continue;
		}
		cnt=0,mi=s;
		for (int i=1;i<n;i++){
			cnt+=(n-i+1);
		}
		if (cnt>k){
			printf ("Impossible\n");
			continue;
		}
		dfs (s,n,cnt);
		if (mi==s){
			printf ("Impossible\n");
		}else{
			cout <<mi <<"\n";
		}
	}
	fclose (stdin);
	fclose (stdout);
	return 0;
}
