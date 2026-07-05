//GZ-041 贵阳市第一中学 周代岳
#include<bits/stdc++.h> 
using namespace std;
int ca,t,a[301],b[301],n,m;
bool flag;
void se(int l,int c[],int head,int end,int nm[]);
bool check(int head,int c[]){
	//cout << "check" << " ";
	for(int i=1;i<=m;i++){
		if(b[i]!=c[head]){
			return 0;
		}
		head++;
		if(head>300) head-=300;
	}
	return 1;
}
bool cz1(int head,int end,int c[],int l,int nm[]){
	nm[l] = 1;
	l--;
	int f = c[head];
	head++;
	if(head>300) head-=300;
	int s = c[head];
	head++;
	end++;
	if(head>300) head-=300;
	if(end>300) end -= 300;
	c[end] = f xor s;
	
	//cout << "cz1" <<endl;
	//for(int i=head;i<=end;i++){
	//	cout << c[i] << " ";
	//}
	//cout << endl;
	
	if(l==0){
		int qwe = check(head,c);
		//cout << qwe << endl;
		if(qwe){
			cout << "Yes" << endl;
			for(int i=n-m;i>0;i--){
				cout << nm[i] << " ";
			}
			cout << endl;
			flag =1;
			return 1;
		}
		return 0;
	} 
	se(l,c,head,end,nm);
	return 0;
}
bool cz2(int head,int end,int c[],int l,int nm[]){
	nm[l] = 2;
	l--;
	int f = c[end];
	end--;
	if(end<1) end+=300;
	int s = c[end];
	head--;
	end--;
	if(end<1) end+=300;
	if(head<1) head+=300;
	c[head] = f xor s;
	
	//cout << "cz2" <<endl;
	//for(int i=head;i<=end;i++){
	//	cout << c[i] << " ";
//	}
	//cout << endl;	
	
	if(l==0){
		int qwe = check(head,c);
		//cout << qwe << endl;
		if(qwe){
			cout << "Yes" << endl;
			for(int i=n-m;i>0;i--){
				cout << nm[i] << " ";
			}
			cout << endl;
			flag =1;
			return 1;
		}
		return 0;
	} 
	se(l,c,head,end,nm);
	return 0;
}
void se(int l,int c[],int head,int end,int nm[]){
	//cout << "se" << " " << "l:" << l << endl;
	cz1(head,end,c,l,nm);
	if(flag) return; 
	cz2(head,end,c,l,nm);
	//cout << "l:" << l << endl;
	return;	
}
void huan(){
	//cout << "huan" << " "; 
	flag =0;
	cin >> n >> m;
	for(int i=1;i<=n;i++){
		cin >> a[i];
	}
	for(int i=1;i<=m;i++){
		cin >> b[i];
	}
	if(n==m&&check(1,a)){
		cout << "Yes" << endl;
		cout << endl;
		return;
	}
	else if(n==m){
		cout << "No" << endl;
	}
	int l = n - m;
	int nm[300];
	se(l,a,1,n,nm);
	if(flag==0) cout << "No" << endl;
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >> ca >> t;
	while(t--){
		huan();
	}
	return 0;
} 
