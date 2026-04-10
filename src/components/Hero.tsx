import React from 'react';

const Hero: React.FC = () => {
  return (
    <section className="relative h-screen flex items-center justify-center overflow-hidden">
      {/* 视频背景 */}
      <div className="absolute inset-0 z-0">
        <div className="absolute inset-0 bg-gradient-to-b from-purple-900/70 to-pink-900/70 z-10"></div>
        <video
          className="w-full h-full object-cover"
          autoPlay
          loop
          muted
          playsInline
        >
          <source src="https://trae-api-cn.mchost.guru/api/ide/v1/text_to_image?prompt=professional%20dancer%20performing%20modern%20dance%20in%20studio%20with%20mirrors%20and%20wooden%20floor&image_size=landscape_16_9" type="video/mp4" />
        </video>
      </div>
      
      {/* 内容 */}
      <div className="container mx-auto px-4 z-20 text-center">
        <h1 className="text-4xl md:text-6xl font-bold text-white mb-6">
          释放你的舞蹈潜能
        </h1>
        <p className="text-xl md:text-2xl text-gray-100 mb-10 max-w-3xl mx-auto">
          无论你是初学者还是专业舞者，我们提供高质量的舞蹈教程和互动练习，帮助你提升舞蹈技巧
        </p>
        <div className="flex flex-col sm:flex-row justify-center gap-4">
          <button className="px-8 py-3 rounded-full bg-gradient-to-r from-purple-600 to-pink-500 text-white font-medium hover:opacity-90 transition-opacity transform hover:scale-105">
            开始学习
          </button>
          <button className="px-8 py-3 rounded-full border-2 border-white text-white font-medium hover:bg-white hover:text-purple-600 transition-colors transform hover:scale-105">
            探索挑战
          </button>
        </div>
      </div>
      
      {/* 向下滚动指示 */}
      <div className="absolute bottom-10 left-1/2 transform -translate-x-1/2 z-20 animate-bounce">
        <svg className="w-6 h-6 text-white" fill="none" stroke="currentColor" viewBox="0 0 24 24">
          <path strokeLinecap="round" strokeLinejoin="round" strokeWidth={2} d="M19 14l-7 7m0 0l-7-7m7 7V3" />
        </svg>
      </div>
    </section>
  );
};

export default Hero;
