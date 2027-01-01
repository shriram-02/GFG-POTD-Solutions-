class Solution {
  public:
    int minDecreasingSub(vector<int>& arr) {

        // Stores the ending elements of subsequences
        multiset<int> st;

        for (int x : arr) {

            // Find the smallest ending element greater than x
            auto it = st.upper_bound(x);

            // Replace it if found, otherwise create a new subsequence
            if (it != st.end())
                st.erase(it);

            // Add x as the new ending element
            st.insert(x);
        }

        return st.size();
    }
};