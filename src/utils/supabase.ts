import { createClient } from '@supabase/supabase-js';

// 注意：在实际生产环境中，这些值应该从环境变量中获取
const supabaseUrl = 'https://your-project.supabase.co';
const supabaseAnonKey = 'your-anon-key';

export const supabase = createClient(supabaseUrl, supabaseAnonKey);
