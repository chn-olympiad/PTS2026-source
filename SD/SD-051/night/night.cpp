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

const int N=1314;
const int M=1314;
int qwq,T,n,m,a[N],b[M],q[N],fr,tl;

inline void INIT(){
	fr=n+1;tl=2*n;
	for(int i=fr;i<=tl;i++){
		q[i]=a[i-n];
	}
}

signed main(){
	//freopen("night2.in","r",stdin);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	qwq=read(),T=read();
	while(T--){
		n=read(),m=read();
		for(int i=1;i<=n;i++){
			a[i]=read();
		}
		for(int i=1;i<=m;i++){
			b[i]=read();
		}
		if(n==m){
			int fl=0;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					fl=1;break;
				}
			}
			if(!fl){
				printf("Yes\n\n");
			}
			else{
				printf("No\n");
			}
		}
		else if(m==1){
			int xans=0;
			for(int i=1;i<=n;i++){
				xans^=a[i];
			}
			if(xans==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++){
					printf(" 2");
				}
				printf("\n");
			}
			else{
				printf("No\n");
			}
		}
		else if((n-m)<=16){
			int fll=0;
			for(int i=0;i<(1<<(n-m));i++){
				INIT();
				for(int j=0;j<(n-m);j++){
					if(((i>>j)&1)){//2
						//printf("opt:2\n");
						int x1=q[tl--];int x2=q[tl--];
						q[--fr]=x1^x2;
					}
					else{//1
						//printf("opt:1\n");
						int x1=q[fr++];int x2=q[fr++];
						q[++tl]=x1^x2;
					}
					//printf("current q:\n");
					//for(int i=fr;i<=tl;i++){
					//	printf("%lld ",q[i]);
					//}
					//printf("\n");
				}
				int fl=0;
				for(int j=fr;j<=tl;j++){
					if(q[j]!=b[j-fr+1]){
						fl=1;break;
					}
				}
				if(!fl){
					printf("Yes\n");
					for(int j=0;j<(n-m);j++){
						printf("%lld ",(((i>>j)&1)+1));
					}
//					printf("%lld",(i&1)+1);
//					for(int j=1;j<(n-m);j++){
//						printf(" %lld",(((i>>j)&1)+1));
//					}
					printf("\n");
					fll=1;break;
				}
			}
			if(fll==0){
				printf("No\n");
			}
		}
		else{
			printf("No\n");
		}
	}
	return 0;
}
//Luogu ID:1010629(@qwqSW)&1961609(@__Nahida__)。AFOed on 2025.11.29。
//---反正也是来省选摸鱼的，在这随便写写吧---
 
//Genshin Impact,启动!

//I often recall the past.
//我常常追忆过去。
//生命瞬间定格在脑海。我将背后的时间裁剪、折叠、蜷曲，揉捻成天上朵朵白云。
//云朵之间亦有区别：积云厚重，而卷云飘渺。后面忘了。

//我永远喜欢纳西妲！！！草木逢春，慧如横沙，神爱世人，妲门永存！
//说真的淡游好久了。。。不知道现在那边怎么样了

//现在是北京时间12:05分。说真的才AFO三个月就没什么感觉了。

//Win@2026SH_Day1#AK!

//12:28：感觉自己失忆了。所以再次严肃默写《追忆》：
//I often recall the past.
//我常常追忆过去。
//生命瞬间定格在脑海。我将背后的时间裁剪、折叠、蜷曲，揉捻成天上朵朵白云。
//云朵之间亦有区别：积云厚重，而卷云飘渺。后面忘了。
//好吧又失忆了。

//12:41：啊啊啊啊啊真的失忆了

//12:53：祝看到这句话的人数学分数150 

//13:09：在省选的第一天之炮灰坐牢
