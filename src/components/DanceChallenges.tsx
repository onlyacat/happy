import React from 'react';
import { Challenge } from '../types';

// 模拟挑战数据
const mockChallenges: Challenge[] = [
  {
    id: '1',
    title: '30天街舞挑战',
    description: '连续30天学习街舞基础动作，每天进步一点',
    thumbnail: 'https://trae-api-cn.mchost.guru/api/ide/v1/text_to_image?prompt=30%20day%20hip%20hop%20challenge%20poster&image_size=landscape_4_3',
    video_url: '#',
    start_date: '2024-01-01',
    end_date: '2024-01-30',
    participants: 1200,
    created_at: '2023-12-25'
  },
  {
    id: '2',
    title: '爵士舞编舞挑战',
    description: '学习并表演一段完整的爵士舞编舞',
    thumbnail: 'https://trae-api-cn.mchost.guru/api/ide/v1/text_to_image?prompt=jazz%20dance%20choreography%20challenge&image_size=landscape_4_3',
    video_url: '#',
    start_date: '2024-01-15',
    end_date: '2024-02-15',
    participants: 850,
    created_at: '2024-01-10'
  },
  {
    id: '3',
    title: '现代舞表现力挑战',
    description: '通过现代舞表达情感，提升表现力',
    thumbnail: 'https://trae-api-cn.mchost.guru/api/ide/v1/text_to_image?prompt=modern%20dance%20expression%20challenge&image_size=landscape_4_3',
    video_url: '#',
    start_date: '2024-02-01',
    end_date: '2024-02-29',
    participants: 620,
    created_at: '2024-01-20'
  }
];

const DanceChallenges: React.FC = () => {
  return (
    <section className="py-20 bg-white">
      <div className="container mx-auto px-4">
        <div className="text-center mb-12">
          <h2 className="text-3xl md:text-4xl font-bold mb-4">舞蹈挑战</h2>
          <p className="text-gray-600 max-w-2xl mx-auto">
            参与热门舞蹈挑战，与其他舞者一起成长，展示你的舞蹈技巧
          </p>
        </div>
        
        <div className="flex overflow-x-auto gap-6 pb-6">
          {mockChallenges.map((challenge) => (
            <div key={challenge.id} className="flex-shrink-0 w-80 bg-gray-50 rounded-xl shadow-md overflow-hidden hover:shadow-lg transition-shadow">
              <div className="relative">
                <img 
                  src={challenge.thumbnail} 
                  alt={challenge.title} 
                  className="w-full h-48 object-cover"
                />
                <div className="absolute top-3 right-3 bg-pink-500 text-white text-xs font-medium px-2 py-1 rounded-full">
                  {challenge.participants} 人参与
                </div>
              </div>
              <div className="p-4">
                <h3 className="font-bold text-lg mb-2">{challenge.title}</h3>
                <p className="text-gray-600 text-sm mb-4 line-clamp-2">{challenge.description}</p>
                <div className="flex justify-between items-center text-sm text-gray-500 mb-4">
                  <span>开始: {new Date(challenge.start_date).toLocaleDateString()}</span>
                  <span>结束: {new Date(challenge.end_date).toLocaleDateString()}</span>
                </div>
                <button className="w-full py-2 rounded-full bg-gradient-to-r from-purple-600 to-pink-500 text-white hover:opacity-90 transition-opacity">
                  参与挑战
                </button>
              </div>
            </div>
          ))}
        </div>
      </div>
    </section>
  );
};

export default DanceChallenges;
