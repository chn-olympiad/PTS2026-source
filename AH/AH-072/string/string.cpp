#include<bits/stdc++.h>
using namespace std;
string s;
int c,t,n,k,flag;
int len,num[30],sam[205];
void find(int c){
	int cnt=0,flag2=0;
	for(int i=1;i<=c;i++){
		for(int j=i;j<=c;j++){
			flag2=0;
			for(int l=i;l<=j;l++){
				if(num[l]<sam[l-i]){
					cnt++;
					flag2=1;
					break;
				}
				else{
					if(num[l]>sam[l-i]){
						flag2=-1;
						break;
					}
				}
			}
			if(flag2==0&&(j-i+1)<len){
				cnt++;
			}
		}
	}
	/*for(int i=1;i<=c;i++){
		printf("%d",num[i]);
	}
	printf("\n");
	cout<<cnt<<endl;*/
	if(cnt==k){
		int tot=0;
		for(int i=1;i<=c;i++){
			tot=0;
			for(int j=i;j<i+len;j++){
				if(num[j]!=sam[j-i]){
					break;
				}
				else{
					tot++;
				}
			}
			if(tot==len){
				break;
			}
		}
		if(tot==len){
			flag=1;
			for(int i=1;i<=c;i++){
				printf("%d",num[i]);
			}
			printf("\n");
		}
	}
}
void deal(int l,int now){
	if(flag==1){
		return;
	}
	if(now>l){
		find(l);
		return ;
	}
	num[now]=0;
	deal(l,now+1);
	num[now]=1;
	deal(l,now+1);
}
void dfs(){
	for(int i=n;i<=15;i++){
		deal(i,1);
		if(flag){
			return ;
		}
	}
	printf("Impossible\n");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&k);
		flag=0;
		cin>>s;
		len=s.size();
		int sum=0;
		for(int i=0;i<len;i++){
			sam[i]=s[i]-'0';
			sum+=sam[i];
		}
		if(n<=15){
			flag=0;
			memset(num,0,sizeof(num));
			dfs();
		}
	}

	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
