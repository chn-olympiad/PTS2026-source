const int maxn=3e4+10;
int sid,a[maxn],L,R,vis[maxn],st[maxn],tp,val;
vector<int>ans;
void init(int c,int t){
	sid=c;
	return;
}
std::vector<int>perm(int n){
	for(int i=0;i<n;i++){
		vis[i]=0;
	}
	int l=0,r=n-1;
	while(l<=r){
		int mid=(l+r)>>1;
		if(query(l,mid)){
			r=mid-1;
		}
		else{
			l=mid+1;
		}
	}
	a[l]=0;
	vis[0]=1;
	L=R=l;
	for(int i=1;i<n;i++){
		if(vis[i]){
			continue;
		}
		if(query(0,R)>i){
			while(L>0){
				L--;
				st[++tp]=L;
				val=query(L,R);
				if(val>i){
					for(int j=i;j<val;j++){
						a[st[tp]]=j;
						vis[j]=1;
						tp--;
					}
					break;
				}
			}
		}
		else{
			while(R<n){
				R++;
				st[++tp]=R;
				val=query(L,R);
				if(val>i){
					for(int j=i;j<val;j++){
						a[st[tp]]=j;
						vis[j]=1;
						tp--;
					}
					break;
				}
			}
		}
	}
	vector<int>().swap(ans);
	for(int i=0;i<n;i++){
		ans.push_back(a[i]);
	}
	return ans;
}
