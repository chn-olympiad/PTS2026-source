#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,ans=16,d,ts,q[15],h[15][2],r[15],l,sh[55];
string s,num;
void dfs(int lf,int rt,int sum){
	if(sum+l>=ans)return;
	if(d>k)return;
	if(d==k){
		if(sum+l<ans){
			num="";
			for(int i=lf;i>0;i--){
				if(q[i]==0)num=num+"0";
				else num=num+"1";
			}
			num=num+s;
			for(int i=1;i<=rt;i++){
				if(h[i][0]==0)num=num+"0";
				else num=num+"1";
			}
			ans=sum+l;
			return;
		}
	}
	d+=lf+l+rt+1;
	ts++;
	dfs(lf+1,rt,sum+1);
	ts--;
	d=d-(lf+l+rt+1);//往前边加0 
	int ss=0,sss=0;
	if(s!="1")ss=1;
	int f=l-1,p=0;
	if(lf>0){
		for(int i=lf;i>0&&f>0;i--,f--){
			if(q[i]==0){
				if(s[l-f]=='1'){
					p=1;
					sss++;
					ss+=i+l+rt;
					break;
				}
				else ss++;
			}
			else{
				if(s[l-f]=='0'){
					p=2;
					break;
				}
				else ss++;
			}
		}
	}
	if(p==0){
		for(int i=0;i<l&&f>0;i++,f--){
			if(s[i]=='0'){
				if(s[l-f]=='1'){
					sss++;
					ss+=l-i+rt;
					break;
				}
				else ss++;
			}
			else{
				if(s[l-f]=='0'){
					break;
				}
				else ss++;
			}
		}
	}
	d+=ss;ts+=sss;
	q[++lf]=1;
	dfs(lf,rt,sum+1);
	q[lf--]=0;
	d-=ss;ts-=sss;//往前边加1 
	f=l-1-rt;sss=0;ss=0;
	int jl[20],kk=0;
	for(int i=l-f;i<l;i++){
		if(r[i]==0){
			if(s[l-i+rt]=='1'){
				sss++;
				jl[++kk]=i;
				r[i]=1;
			}
			else{
				ss++;
			}
		}
	}
	for(int i=1;i<=rt;i++){
		if(h[i][1]==0){
			if(s[l-i+rt]=='1'){
				sss++;
				jl[++kk]=-i;
				h[i][1]=1;
			}
			else{
				ss++;
			}
		}
	}
	ts+=sss+1;
	d+=ts+ss;
	h[++rt][1]=1;
	dfs(lf,rt,sum+1);
	h[rt--][1]=0;
	d=d-(ts+ss);
	for(int i=1;i<=kk;i++){
		if(jl[kk]>0){
			r[jl[kk]]=0;
		}
		else h[-jl[kk]][1]=0;
	}
	ts=ts-(sss+1);//后面加0
	f=l-1-rt;ss=0;kk=0;
	for(int i=l-f;i<l;i++){
		if(r[i]==0){
			if(s[l-i+rt]=='0'){
				jl[++kk]=i;
				r[i]=-1;
			}
			else{
				ss++;
			}
		}
	}
	for(int i=1;i<=rt;i++){
		if(h[i][1]==0){
			if(s[l-i+rt]=='0'){
				jl[++kk]=-i;
				h[i][1]=-1;
			}
			else{
				ss++;
			}
		}
	}
	d+=ts+ss;
	h[++rt][0]=1;
	dfs(lf,rt,sum+1);
	h[rt--][0]=0;
	d=d-(ts+ss);
	for(int i=1;i<=kk;i++){
		if(jl[kk]>0){
			r[jl[kk]]=0;
		}
		else h[-jl[kk]][1]=0;
	}//后面加1 
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	for(int i=1;i<=50;i++){
		sh[i]=i*(i+1)/2;
	}
	while(t--){
		ts=0;ans=0;d=0;
		scanf("%d%d",&n,&k);
		cin>>s;
		l=n;
		if(c<=3){
			if(s[0]=='1'){
				d=l-1;
				r[0]=-1;
				for(int i=1;i<l;i++){
					if(s[i]=='0'){
						d+=l-i;
						ts++;
						r[i]=1;
					}
					else{
						d++;
						for(int j=i+1;j<l;j++){
							if(s[j]=='0'){
								if(s[j-i]=='1'){
									d+=l-j;
									ts++;
									r[i]=1;
									break;
								}
								else d++;
							}
							if(s[j]=='1'){
								if(s[j-i]=='0'){
									r[i]=-1;
									break;
								}
								else d++;
							}
						}
					}
				}
				if(d>k){
					printf("Impossible\n");
					continue;
				}
				if(d==k){
					cout<<s;
					printf("\n");
					continue;
				}
				dfs(0,0,0);
				if(ans<16){
					cout<<num;
					printf("\n");
					continue;
				}
				else{
					printf("Impossible\n");
					continue;
				}
			}
			else{
				if(l==1){
					printf("Impossible\n");
					continue;
				}
			}
		}
		else if(c>=4&&c<=6){
			if(k<sh[l]){
				printf("Impossible\n");
				continue;
			}
			int mm=1e9,wz=0,hz[1005],hh[1005],ds=0,df=0;
			for(int o=(k-sh[l]+1)%(l-1);o<=(sh[l-1])*2;o+=(l-1)){
				int i=l-1,ll=0;
				int oo=o;
				df=0;
				while(oo>0){
					while(sh[i]<=oo){
						ll+=i+1;
						oo-=sh[i];
						hh[++df]=i;
					}
					i--;
				}
				if(ll<mm+(o-wz)/(l-1)){
					mm=ll;
					wz=o;
					ds=df;
					for(int i=1;i<=df;i++){
						hz[i]=hh[i];
					}
				}
			}
			for(int i=1;i<=l+(k-sh[l]-wz)/(l-1);i++){
				printf("0");
			}
			for(int i=1;i<=ds;i++){
				printf("1");
				for(int j=1;j<=hz[i];j++){
					printf("0");
				}
			}
			printf("\n");
		}
	}
	return 0;
}
//1 3 6 10 15 21 28
//2 3 4 5  6  7  8
