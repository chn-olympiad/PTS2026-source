#include<bits/stdc++.h>

using namespace std;

int c, t, n, m;
long long b[256];
struct que{
	long long nums[256];
	int head, tail;
	
	void addl(long long num){
		if (head==0) head=255;
		else head--;
		nums[head] = num;
	}
	
	void addr(long long num){
		tail++;
		tail %= 256;
		nums[tail] = num;
	}
	
	long long pop(int st){
		long long re;
		if (st==1){
			re = nums[head];
			head++;
			head %= 256;	
		}
		else if (st==2){
			re = nums[tail];
			if (tail==0) tail=255;
			else tail--;
		}
		return re;
	}
};

que a, ans;

int check(que ta){
	for (int i=0; i<m; i++){
		if (ta.nums[(ta.head+i)%256] != b[i]) return 0; 
	}
	return 1;
}

int text(int depth, que ta){
	depth++;
	if(depth==n-m+1) return check(ta);
	long long t1=ta.pop(1), t2=ta.pop(1);
	ta.addr((long long)(t1^t2));
	ans.addr(1);
	if(text(depth, ta)) return 1;
	ans.pop(2);
	ans.addr(2);
	ta.addl(t2);
	ta.addl(t1);
	ta.pop(2);
	ta.addl((long long)(ta.pop(2)^ta.pop(2)));
	if(text(depth, ta)) return 1;
	ans.pop(2);
	return 0;
	
}


int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	cin >> c >> t;
	for (int i=0; i<t; i++){
		cin >> n >> m;
		a.head=0;
		a.tail=-1;
		ans.head=0;
		ans.tail=-1;
		for (int j=0; j<n; j++) {
			long long q;
			cin >> q;
			a.addr(q);
		}
		for (int j=0; j<m; j++) cin >> b[j];
		
		if(text(0, a)) {
			cout << "Yes" << endl;
			for (int j=0; j<n-m; j++) cout<<ans.nums[(ans.head+j)%256]<<' ' ; 
			cout << endl;
		}
		else cout << "No" << endl;
	}
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}
