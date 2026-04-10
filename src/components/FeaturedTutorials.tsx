import React from 'react';
import { Tutorial } from '../types';

// 模拟教程数据
const mockTutorials: Tutorial[] = [
  {
    id: '1',
    title: '现代舞基础技巧',
    description: '学习现代舞的基本动作和技巧，适合初学者',
    thumbnail: 'https://trae-api-cn.mchost.guru/api/ide/v1/text_to_image?prompt=modern%20dance%20basic%20techniques%20in%20studio&image_size=square',
    video_url: '#',
    category: '现代舞',
    difficulty: 'beginner',
    duration: 1200,
    instructor_id: '1',
    created_at: '2024-01-01',
    views: 12000,
    likes: 500
  },
  {
    id: '2',
    title: '街舞入门',
    description: '掌握街舞的基本动作和节奏感',
    thumbnail: 'https://trae-api-cn.mchost.guru/api/ide/v1/text_to_image?prompt=hip%20hop%20dance%20beginner%20class&image_size=square',
    video_url: '#',
    category: '街舞',
    difficulty: 'beginner',
    duration: 900,
    instructor_id: '2',
    created_at: '2024-01-02',
    views: 9500,
    likes: 450
  },
  {
    id: '3',
    title: '爵士舞进阶',
    description: '提升爵士舞技巧，学习复杂的编舞',
    thumbnail: 'https://trae-api-cn.mchost.guru/api/ide/v1/text_to_image?prompt=jazz%20dance%20advanced%20moves&image_size=square',
    video_url: '#',
    category: '爵士舞',
    difficulty: 'intermediate',
    duration: 1500,
    instructor_id: '3',
    created_at: '2024-01-03',
    views: 8000,
    likes: 400
  },
  {
    id: '4',
    title: '芭蕾舞基础',
    description: '学习芭蕾舞的基本姿势和动作',
    thumbnail: 'https://trae-api-cn.mchost.guru/api/ide/v1/text_to_image?prompt=ballet%20basic%20positions%20in%20studio&image_size=square',
    video_url: '#',
    category: '芭蕾舞',
    difficulty: 'beginner',
    duration: 1800,
    instructor_id: '4',
    created_at: '2024-01-04',
    views: 7500,
    likes: 380
  }
];

const FeaturedTutorials: React.FC = () => {
  return (
    <section className="py-20 bg-gray-50">
      <div className="container mx-auto px-4">
        <div className="text-center mb-12">
          <h2 className="text-3xl md:text-4xl font-bold mb-4">热门教程</h2>
          <p className="text-gray-600 max-w-2xl mx-auto">
            探索最受欢迎的舞蹈教程，从基础到进阶，适合不同水平的舞者
          </p>
        </div>
        
        <div className="grid grid-cols-1 sm:grid-cols-2 lg:grid-cols-4 gap-6">
          {mockTutorials.map((tutorial) => (
            <div key={tutorial.id} className="bg-white rounded-xl shadow-md overflow-hidden hover:shadow-lg transition-shadow">
              <div className="relative">
                <img 
                  src={tutorial.thumbnail} 
                  alt={tutorial.title} 
                  className="w-full h-48 object-cover"
                />
                <div className="absolute top-3 right-3 bg-purple-600 text-white text-xs font-medium px-2 py-1 rounded-full">
                  {tutorial.difficulty === 'beginner' ? '初级' : tutorial.difficulty === 'intermediate' ? '中级' : '高级'}
                </div>
                <div className="absolute bottom-0 left-0 right-0 bg-gradient-to-t from-black/70 to-transparent p-4">
                  <p className="text-white text-sm">{tutorial.category}</p>
                </div>
              </div>
              <div className="p-4">
                <h3 className="font-bold text-lg mb-2">{tutorial.title}</h3>
                <p className="text-gray-600 text-sm mb-4 line-clamp-2">{tutorial.description}</p>
                <div className="flex justify-between items-center text-sm text-gray-500">
                  <span>{Math.floor(tutorial.duration / 60)} 分钟</span>
                  <span>{tutorial.views} 次观看</span>
                </div>
                <button className="mt-4 w-full py-2 rounded-full bg-purple-600 text-white hover:bg-purple-700 transition-colors">
                  开始学习
                </button>
              </div>
            </div>
          ))}
        </div>
      </div>
    </section>
  );
};

export default FeaturedTutorials;
