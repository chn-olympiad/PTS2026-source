#include<bits/stdc++.h>
using namespace std;
string s,now;
bool flag=1;
int n,k,c,T,b[25];
int check(){
	bool doessbelongtonow=0;
	int cnt=0;
	for(int l=1;l<(int)now.size();l++){
		string t=" ";
		for(int r=l;r<(int)now.size();r++){
			t+=now[r];
			if(t<s)cnt++;
			if(t==s)doessbelongtonow=1;
		}
	}if(doessbelongtonow)return cnt;
	else return -1;
}void produce(){
//	for(int i=0;i<=(1<<15)-1;i++){
//		now=" ";
//		int bnow=i,bcnt=0;
//		while(bnow){
//			b[++bcnt]=bnow%2;
//			bnow/=2;
//		}for(int j=bcnt;j;j--){
//			now+='0'+b[j];
//		}
//		if(check()==k){
//			for(int j=1;j)
//			flag=0;
//			return;
//		}
//	}
	queue<string>q;
	q.push(" 0");
	q.push(" 1");
	while(!q.empty()){
		now=q.front();
		q.pop();
//		cout<<now<<"\n";
		if(check()==k){
			for(int i=1;i<(int)now.size();i++)
				cout<<now[i];
			cout<<"\n";
			flag=0;
			return;
		}if(now.size()<=15){
			string firstpossibleanswer=now+"0";
			q.push(firstpossibleanswer);
			string secondpossibleanser=now+"1";
			q.push(secondpossibleanser);
		}
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		now=" ";
		flag=1;
		scanf("%d%d",&n,&k);
		cin>>s;
		s=" "+s;
		if(c==1||c==2||c==3){
			if(s=="0"&&k){
				printf("Impossible\n");
				continue;
			}
			produce();
			if(flag)printf("Impossible\n");
		}if(c==4||c==5||c==6){
			if((n-1)*(n+2)/2>=k){printf("Impossible\n");continue;}
			int changshu=(n*n-3*n+2)/2;
//			printf("%d\n",changshu);
//			while(k>=kekongfanwei){
//				int maxpossiblecnt=(k+changshu)/(n-1);
//				k-=maxpossiblecnt*(n-1)-changshu;
////				printf("%d %d\n",maxpossiblecnt,k);
//				for(int i=1;i<=maxpossiblecnt;i++){
//					printf("0");
//				}if(k)printf("1");
//			}
//			
			int maxcnt=(k+changshu)/(n-1),min1=2e9,mincnt=0;
			for(int i=1;i<=maxcnt;i++){
				int nowcnt=i+1,nowk=k-(i*(n-1)-changshu);
				while(nowk>0){
					int maxpossiblecnt=0;
					for(;maxpossiblecnt<n;){
						maxpossiblecnt++;
						if((maxpossiblecnt+1)*maxpossiblecnt>2*nowk){
							maxpossiblecnt--;
							break;
						}
					}nowk-=(maxpossiblecnt+1)*maxpossiblecnt/2;
					nowcnt+=maxpossiblecnt+1;
				}
				if(nowcnt<=min1){
					mincnt=i,min1=nowcnt;
				}
			}
			k-=mincnt*(n-1)-changshu;
			for(int i=1;i<=mincnt;i++){
				printf("0");
			}if(k)printf("1");
			while(k>0){
				int maxpossiblecnt=1;
				for(;maxpossiblecnt<n-1;maxpossiblecnt++){
					if((maxpossiblecnt+1)*maxpossiblecnt>2*k){
						maxpossiblecnt--;
						break;
						}
					}k-=(maxpossiblecnt+1)*maxpossiblecnt/2;
				for(int i=1;i<=maxpossiblecnt;i++){
					printf("0");
				}if(k)printf("1");
			}printf("\n");
		}
//		if(c==7||c==8||c==9){
////			//我们假设知道答案是x个字符的，我们可以由x个0修改到正确答案，对于连续修改超过n个字符，那么除了后n个字符中i位置的修正就会使字典序小的的子串减少-i+(x-n+2)个
////			// 假设在l-r的位置把0改成1，则子串数量减少(r-l+1-n)*(x-n+2)-(r-l-n+2)*(r+l+1)/2
//			//换而言之我们可以要求有1...x中的一部分不计入字串数量 
//			if(n*(n-1)>2*k)printf("Impossible\n");
//			k-=n*(n-1)/2;
//			for(int x=1;x)
//		}
		
	}
	return 0;
}
