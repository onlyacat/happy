import React from 'react';

const Navbar: React.FC = () => {
  return (
    <nav className="fixed top-0 left-0 right-0 z-50 bg-white/90 backdrop-blur-sm shadow-sm">
      <div className="container mx-auto px-4 py-3 flex justify-between items-center">
        <div className="flex items-center space-x-2">
          <div className="w-10 h-10 rounded-full bg-gradient-to-r from-purple-600 to-pink-500 flex items-center justify-center">
            <span className="text-white font-bold text-xl">D</span>
          </div>
          <span className="text-2xl font-bold bg-clip-text text-transparent bg-gradient-to-r from-purple-600 to-pink-500">
            舞蹈应用
          </span>
        </div>
        
        <div className="hidden md:flex items-center space-x-8">
          <a href="/" className="text-gray-800 hover:text-purple-600 transition-colors">首页</a>
          <a href="/tutorials" className="text-gray-800 hover:text-purple-600 transition-colors">教程</a>
          <a href="/challenges" className="text-gray-800 hover:text-purple-600 transition-colors">挑战</a>
          <a href="/profile" className="text-gray-800 hover:text-purple-600 transition-colors">个人中心</a>
        </div>
        
        <div className="flex items-center space-x-4">
          <button className="px-4 py-2 rounded-full border border-purple-600 text-purple-600 hover:bg-purple-50 transition-colors">
            登录
          </button>
          <button className="px-4 py-2 rounded-full bg-gradient-to-r from-purple-600 to-pink-500 text-white hover:opacity-90 transition-opacity">
            注册
          </button>
        </div>
      </div>
    </nav>
  );
};

export default Navbar;
