class Solution {
public:
    vector<int> findNSE(vector<int>& nums){
        int n=nums.size();
        vector<int> nse(n);
        stack<int> st;
        for(int i=n-1;i>=0;i--){
            while(!st.empty() && nums[st.top()]>=nums[i]){
                st.pop();
            }
            nse[i]=st.empty()?n:st.top();
            st.push(i);
        }
        return nse;
    }
    vector<int> findPSEE(vector<int>& nums){
        int n=nums.size();
        vector<int> psee(n);
        stack<int> st;
        for(int i=0;i<n;i++){
            while(!st.empty() && nums[st.top()]>nums[i]){
                st.pop();
            }
            psee[i]=st.empty()?-1:st.top();
            st.push(i);
        }
        return psee;
    }
    vector<int> findNGE(vector<int>& nums){
        int n=nums.size();
        vector<int> nge(n);
        stack<int> st;
        for(int i=n-1;i>=0;i--){
            while(!st.empty() && nums[st.top()]<=nums[i]){
                st.pop();
            }
            nge[i]=st.empty()?n:st.top();
            st.push(i);
        }
        return nge;
    }
    vector<int> findPGEE(vector<int>& nums){
        int n=nums.size();
        vector<int> pgee(n);
        stack<int> st;
        for(int i=0;i<n;i++){
            while(!st.empty() && nums[st.top()]<nums[i]){
                st.pop();
            }
            pgee[i]=st.empty()?-1:st.top();
            st.push(i);
        }

        return pgee;
    }

    long long subarraymax(vector<int>& nums){
        int n=nums.size();
        vector<int> nge=findNGE(nums);
        vector<int> pgee=findPGEE(nums);
        long long sum=0;
        for(int i=0;i<n;i++){
            long long left=i-pgee[i];
            long long right=nge[i]-i;
            sum=sum+(left*right*nums[i]);
        }
        return sum;
    }
    long long subarraymin(vector<int>& nums){
        int n=nums.size();
        vector<int> nse=findNSE(nums);
        vector<int>psee=findPSEE(nums);
        long long sum=0;
       
        for(int i=0;i<n;i++){
            long long left=i-psee[i];
            long long right=nse[i]-i;
            sum=sum+(left*right*nums[i]);
        }
        return sum;
    }
    long long subArrayRanges(vector<int>& nums) {
       
       long long largest=subarraymax(nums);
       long long smallest=subarraymin(nums);
       return (largest-smallest); 
    }
};
