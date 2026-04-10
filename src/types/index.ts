// 用户数据
export interface User {
  id: string;
  email: string;
  name: string;
  avatar: string;
  role: 'user' | 'professional';
  created_at: string;
}

// 教程数据
export interface Tutorial {
  id: string;
  title: string;
  description: string;
  thumbnail: string;
  video_url: string;
  category: string;
  difficulty: 'beginner' | 'intermediate' | 'advanced';
  duration: number;
  instructor_id: string;
  created_at: string;
  views: number;
  likes: number;
}

// 教程步骤
export interface TutorialStep {
  id: string;
  tutorial_id: string;
  order: number;
  title: string;
  description: string;
  video_url: string;
  image_url: string;
}

// 舞蹈挑战
export interface Challenge {
  id: string;
  title: string;
  description: string;
  thumbnail: string;
  video_url: string;
  start_date: string;
  end_date: string;
  participants: number;
  created_at: string;
}

// 用户作品
export interface UserVideo {
  id: string;
  user_id: string;
  title: string;
  description: string;
  video_url: string;
  thumbnail: string;
  challenge_id: string | null;
  created_at: string;
  likes: number;
}

// 用户收藏
export interface UserFavorite {
  id: string;
  user_id: string;
  tutorial_id: string;
  created_at: string;
}

// 用户学习进度
export interface UserProgress {
  id: string;
  user_id: string;
  tutorial_id: string;
  completed_steps: number;
  total_steps: number;
  last_accessed: string;
}
