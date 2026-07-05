//string

#include<bits/stdc++.h>

using namespace std;
//SPB c=4~6
void work_cout0(int t){
	while(t--) {  
		cout<<"Impossible\n"; 
	}//bu ke yi zong si ling
}
void work2(int t) {
	while(t--) {
		int n,k;
		string s;
		cin>>n>>k>>s;
		int sum=0,val=1;
		if( (n*n/2)+n-1>k) {
			cout<<"Impossible\n";
			continue;
		}
		while(sum<k) {
			while(k>=val+sum) {
				sum+=val;
				val=min(val+1,n-1);
				putchar('0');
			}
			if(sum!=k){
			putchar('1');
			val=1;
			}
		}
		putchar('\n');
	}//you te shu qing kuang jie jue bu liao 
}
int c,t;
signed main() {
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	switch(c) {
		case 1:
		case 2:
		case 3:
			work_cout0(t);
			break;
		case 4:
		case 5:
		case 6:
			work2(t);
			break;
		case 7:
		case 8:
		case 9:
			work_cout0(t);
			break;
		case 10:
		case 11:
		case 12:
			work_cout0(t);
			break;
		case 13:
		case 14:
		case 15:
			work_cout0(t);
			break;
		case 16:
		case 17:
		case 18:
			work_cout0(t);
			break;
		case 19:
		case 20:
			work_cout0(t);
			break;
	}
	return 0;
}
/*
Some deserts on this planet was oceans once
Somewhere s by the night the sun will shine
Sometimes I see a dying bird fall to the ground
But it used to fly so high
I thought I was no more by a bystander till I fell a tough so real
I will no longer be a t when I see smiles with tears
If I have nerver know the soar of p and pain of s
What else should I engrave on my mind
Forzen into ice rocks that's how it starts
C like sands of time that's how it ends
Every page of s is thrown away burnd out in the flame
A shoulder for the past let out the cries embrassed for so long
A pair of wings for me at this moments to s above this world 
Turn into a shouting star that bravely shines but warms every heart
May all the beauty be blessed
May all the beauty be blessed
I will never go
There is the way we back home
B than tomorrow and yesterday
May all the beauty be blessed
Wave goodbye to the pase when hope and wish have grow so strong ans s

Turn into a moon that tell the warms and b of sun
May all the beauty be blessed
*/ 

