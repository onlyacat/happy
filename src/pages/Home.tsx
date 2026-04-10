import React from 'react';
import Navbar from '../components/Navbar';
import Hero from '../components/Hero';
import FeaturedTutorials from '../components/FeaturedTutorials';
import DanceChallenges from '../components/DanceChallenges';
import Footer from '../components/Footer';

const Home: React.FC = () => {
  return (
    <div className="min-h-screen bg-white">
      <Navbar />
      <Hero />
      <FeaturedTutorials />
      <DanceChallenges />
      <Footer />
    </div>
  );
};

export default Home;
