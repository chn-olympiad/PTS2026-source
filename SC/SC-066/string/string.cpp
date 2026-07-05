#include<bits/stdc++.h>
using namespace std;

int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch<='9'&&ch>='0'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
int c,t,n,k,le;
char st[210],bl[210];
int l,r,len;
bool an=0;
int ji=0;
void ce(){
	ji++;
//	cout<<ji<<"检验"<<endl;
//	if(ji!=3) return;
//	for(int i=1;i<=len;i++){
//		cout<<bl[i];
//	}
//	cout<<endl;
	int cnt=0;
	for(int i=1;i<=len;i++){
		if(cnt>k) return;
		int j=1;
//		cout<<i<<" "<<cnt<<endl;
		while(j<=le&&i+j-1<=len&&bl[i+j-1]==st[j]) j++;
//		cout<<j<<endl;
		if(j==le+1){
			cnt+=le-1;
			continue;
		}	
		if(i+j-1>len){
			cnt+=j-1;
			continue;
		}
		if(bl[i+j-1]>st[j]){
			cnt+=j-1;
			continue;
		}
//		cout<<i<<" "<<j<<"???"<<endl;
		cnt+=len-i+1;
//		cout<<cnt<<"!!!"<<endl;
		if(cnt>k) return;
	}
//	cout<<cnt<<"??"<<endl;
	if(cnt==k) an=1;
}
void rbl(int o){
//	cout<<o<<"??"<<endl;
	if(o==l+le){
		ce();
		return;
	}
	bl[o]='1';
	rbl(o-1);
	if(an==1) return ;
	bl[o]='0';
	rbl(o-1);
}
void lbl(int o){
//	cout<<o<<"?"<<endl;
	if(o>l){
		rbl(len);
		return;
	}
	bl[o]='1';
	lbl(o+1);
	if(an==1) return;
	bl[o]='0';
	lbl(o+1);
}
bool p1=1;
int wei[2100],wlen=0;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read(),t=read();
	while(t--){
		wlen=0;
		p1=1;
		an=0;
		n=read(),k=read();
//		cout<<"??"<<endl;
		scanf("%s",st+1);
		le=strlen(st+1);
		for(int i=1;i<=le;i++){
			if(st[i]!='0'){
				p1=0;
				break;
			}
		}

		if(c<=3){
			for(len=le;len<=15;len++){//!!!!测试长度
				for(l=len-le;l>=0;l--){
					r=len-le-l;
					for(int i=1;i<=le;i++) bl[i+l]=st[i];
//					cout<<"!!!准备开始"<<l<<" "<<r<<" "<<len<<endl;
					lbl(1);
					if(an) break;
				}
				if(an) break;
			}
			if(an){
				for(int i=1;i<=len;i++){
					printf("%c",bl[i]);
				}
				printf("\n");
			}
			else {
				printf("Impossible\n");
			}
		}
		else if(p1){
			if(p1&&le==1){
				printf("Impossible\n");
				continue;
			}
			int rans=0;
			for(int i=le;i>1;i--){
				rans+=i;
				if(rans>k) break;
			}
//			cout<<rans<<"???"<<endl;
			if(rans>k){
				printf("Impossible\n");
				continue;
			}
			if(rans==k){
				for(int i=1;i<=le;i++){
					printf("0");
				}
				cout<<endl;
				continue;
			}
			l=1,r=k,len=1;
			while(l<r){
//				cout<<l<<" "<<r<<"??"<<endl;
				if(len>=le-1){
					if(r-(le-1)+1>=l+1) r-=(le-1)-1,l++,len++;
					else wei[++wlen]=l,l++,len=1;
				}
				else{
					if(r-len>=l+1) r-=len,l++,len++;
					else wei[++wlen]=l,l++,len=1;
				}
			}
			wei[++wlen]=r;
//			cout<<l<<" "<<r<<"??"<<endl;
//			for(int i=1;i<=wlen;i++) cout<<wei[i]<<" ";
//			cout<<endl;
			l=1;
			for(int i=1;i<=wlen;i++){
				while(l<=wei[i]){
					printf("0");
					l++;
				}
				if(i!=wlen)printf("1");
			}
			cout<<endl;
		}
		else printf("Impossible\n");
	}
	return 0;
}