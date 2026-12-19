impl Solution {
    pub fn is_prefix_string(s: String, words: Vec<String>) -> bool {
        let tw = words.len();
        let mut idx: usize = 0;
        let sl = s.len();

        for i in 0..tw {
            for j in 0..words[i].len() {
                if s.as_bytes()[idx] != words[i].as_bytes()[j] {
                    return false;
                }

                idx += 1;

                if idx == sl {
                    return j == (words[i].len() - 1);
                }
            }
        }

        false
    }
}