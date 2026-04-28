import { useMemo } from 'react';
import { Dimensions, Platform } from 'react-native';
import { getDeviceType } from '@/utils/responsive';
import { isRunningOnMac } from '@/utils/platform';
import { useLocalSettings } from '@/sync/storage';

export function getDefaultMaxWidth(): number {
    const deviceType = getDeviceType();
    
    if (deviceType === 'phone' && Platform.OS !== 'web') {
        const { width, height } = Dimensions.get('window');
        return Math.max(width, height);
    }

    if (isRunningOnMac()) {
        return Number.POSITIVE_INFINITY;
    }
    
    return 800;
}

export function getDefaultHeaderMaxWidth(): number {
    const deviceType = getDeviceType();
    
    if (deviceType === 'phone' && Platform.OS !== 'web') {
        const { width, height } = Dimensions.get('window');
        return Math.max(width, height);
    }

    if (isRunningOnMac()) {
        return 1400;
    }
    
    return 800;
}

export function useLayoutConfig() {
    const localSettings = useLocalSettings();
    
    return useMemo(() => {
        const maxWidth = localSettings.customMaxWidth ?? getDefaultMaxWidth();
        const headerMaxWidth = localSettings.customHeaderMaxWidth ?? getDefaultHeaderMaxWidth();
        
        return { maxWidth, headerMaxWidth };
    }, [localSettings.customMaxWidth, localSettings.customHeaderMaxWidth]);
}

export const layout = {
    maxWidth: getDefaultHeaderMaxWidth(),
    headerMaxWidth: getDefaultMaxWidth()
}