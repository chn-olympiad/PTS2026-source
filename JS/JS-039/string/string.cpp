#include<stdio.h>

const int N=505;

int c,T,n,m,k;
char s[N],t[N];

bool check(){
	int i,j,a1=0,a2=0;

	for(i=0;i<m;i++)
		for(j=0;j<n&&i+j<m;j++)
			if(s[j]==t[i+j]){
				if(j==n-1) a1=1;
				else a2++;
			}else if(s[j]<t[i+j]) break;
			else{
				a2+=m-i-j;
				break;
			}

	return a1&&a2==k;
}

void solveA(){
	int i,e;

	for(m=n;m<16;m++)
		for(e=0;e<(1<<m);e++){
			for(i=0;i<m;i++)
				t[i]=(e>>i&1)+48;

			if(check()) return ;
		}

	m=0;
}

int calc(int x){
	int res=0,i,a;

	for(i=n-1;i;i--){
		a=i*(i+1)/2;
		res+=x/a*(i+1);
		x%=a;
	}

	return res;
}

void solveB(){
	int i,cur=n*(n+1)/2-1,mn=N,p=n,x;
	
	if(cur>k){
		m=0;
		return ;
	}

	for(m=0;m<n;m++) t[m]=s[m];

	while(cur<k){
		x=calc(k-cur);

		if(x<mn) mn=x,p=m;

		t[m++]='0',cur+=n-1;
	}

	if(cur==k) return ;

	m=p,cur=n*(n+1)/2-1+(n-1)*(m-n);
	
	while(cur<k){
		t[m++]='1';

		for(i=1;cur+i<=k;i++){
			t[m++]='0';
			cur+=i;
		}
	}
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	scanf("%d%d",&c,&T);

	while(T--){
		scanf("%d%d%s",&n,&k,s);

		if(c<=3) solveA();
		else if(c<=6) solveB();
		else if(c<=9){
			;
		}else if(c<=12){
			;
		}else{
			;
		}

		t[m]='\0';

		if(check()) printf("%s\n",t);
		else puts("Impossible");
	}

	return 0;
}