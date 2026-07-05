#include<bits/stdc++.h>
#define int long long
using namespace std;

inline int read(){
	int x=0,f=1;char c=getchar();
	while(c<48){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>47) x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return x*f;
}

inline void write(int x){
	if(x<0) putchar('-'),x=-x;
	if(x<10) putchar(x+'0');
	else write(x/10),putchar(x%10+'0');
}

const int N=220;
const int M=5207;
const int K=3050;
int n,k,qwq,T;
char c[M];

signed main(){
	//freopen
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	qwq=read(),T=read();
	while(T--){
		n=read(),k=read();
		scanf("%s",c+1);
		if(4<=qwq&&qwq<=6){
			int ans=0;
			for(int i=n;i<=M;i++){
				//printf("(2*%lld-%lld+2)*(%lld-1)/2==%lld\n",i,n,n,(2*i-n+2)*(n-1)/2);
				if((2*i-n+2)*(n-1)/2==k){
					ans=i;break;
				}
				else if((2*i-n+2)*(n-1)/2>k){
					break;
				}
			}
			if(!ans){
				printf("Impossible\n");
			}
			else{
				//printf("ans=%lld\n",ans);
				for(int i=1;i<=ans;i++){
					printf("0");
				}
				printf("\n");
			}
		}
		else if(7<=qwq&&qwq<=9){
			int ans=0;
			for(int i=n;i<=M;i++){
				//printf("(2*%lld-%lld+2)*(%lld-1)/2==%lld\n",i,n,n,(2*i-n+2)*(n-1)/2);
				if(((2*i-n+1)*n/2)-1==k){
					ans=i;break;
				}
				else if(((2*i-n+1)*n/2)-1>k){
					break;
				}
			}
			if(!ans){
				printf("Impossible\n");
			}
			else{
				//printf("ans=%lld\n",ans);
				for(int i=1;i<=ans;i++){
					printf("0");
				}
				printf("\n");
			}
		}
		else{
			printf("Impossible\n");
		}
	}
	return 0;
}
//Genshin Impact,启动!

//I often recall the past.
//我常常追忆过去。
//生命瞬间定格在脑海。我将背后的时间裁剪、折叠、蜷曲，揉捻成天上朵朵白云。
//云朵之间亦有区别：积云厚重，而卷云飘渺。后面忘了。

//我永远喜欢纳西妲！！！草木逢春，慧如横沙，神爱世人，妲门永存！
//说真的淡游好久了。。。不知道现在那边怎么样了

//Luogu ID:1010629 @qwqSW & 1961609 @__Nahida__。AFOed on 2025.11.29。 
