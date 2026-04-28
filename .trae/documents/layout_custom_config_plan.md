# Layout Custom Config Implementation Plan

## Overview
The goal is to make layout configuration values (`maxWidth`, `headerMaxWidth`) customizable by users through the local settings system, instead of being hardcoded based on device type.

## Current State Analysis

### Files Involved
1. **`/workspace/packages/happy-app/sources/components/layout.ts`**
   - Currently defines hardcoded `maxWidth` and `headerMaxWidth` values based on device type
   - Used by 30+ components throughout the app

2. **`/workspace/packages/happy-app/sources/sync/localSettings.ts`**
   - Contains the LocalSettings schema using Zod
   - Manages device-specific settings that are not synced

### Current Layout Logic
```typescript
// Current hardcoded values
- Phone (non-web): Uses window dimensions
- Mac: Infinity (maxWidth), 1400 (headerMaxWidth)
- Tablets/Web: 800px (both)
```

## Implementation Plan

### Step 1: Add Layout Settings to LocalSettings Schema
**File:** `/workspace/packages/happy-app/sources/sync/localSettings.ts`

- Add new optional fields for custom layout configuration:
  - `customMaxWidth`: Optional number for custom max width
  - `customHeaderMaxWidth`: Optional number for custom header max width

### Step 2: Create Configurable Layout Hook
**File:** `/workspace/packages/happy-app/sources/components/layout.ts` (modify)

- Convert from static values to a hook that reads from local settings
- Fall back to current hardcoded logic when custom values are not set
- Create a `useLayoutConfig` hook for reactive updates

### Step 3: Update Components to Use Configurable Layout
**Files:** All components using `layout.maxWidth` or `layout.headerMaxWidth`

- Update imports to use the new hook or configurable layout object
- Ensure components react to setting changes

### Step 4: Add Settings UI for Layout Configuration
**File:** `/workspace/packages/happy-app/sources/app/(app)/settings/` (new or existing settings file)

- Add UI controls for users to customize layout widths
- Include appropriate input validation

## Technical Details

### Schema Changes
```typescript
// New fields to add to LocalSettingsSchema
customMaxWidth: z.number().optional().describe('Custom max width for layout containers'),
customHeaderMaxWidth: z.number().optional().describe('Custom max width for headers'),
```

### Layout Hook Design
```typescript
export function useLayoutConfig() {
    const localSettings = useLocalSettings();
    
    const maxWidth = localSettings.customMaxWidth ?? getDefaultMaxWidth();
    const headerMaxWidth = localSettings.customHeaderMaxWidth ?? getDefaultHeaderMaxWidth();
    
    return { maxWidth, headerMaxWidth };
}
```

## Dependencies and Considerations

1. **Dependency on LocalSettings Hook**: Need to check how local settings are accessed in components
2. **Backward Compatibility**: Must maintain current behavior when custom settings are not configured
3. **Reactivity**: Changes to layout settings should trigger component re-renders
4. **Validation**: Ensure custom values are positive numbers within reasonable bounds

## Risk Assessment

| Risk | Mitigation |
|------|------------|
| Components not updating when settings change | Use proper React hooks for reactivity |
| Invalid user input | Add validation in schema and UI |
| Performance impact from frequent recalculation | Memoize layout values |
| Breaking changes | Maintain backward compatibility with existing static exports |

## Files to Modify

1. `/workspace/packages/happy-app/sources/sync/localSettings.ts` - Add schema fields
2. `/workspace/packages/happy-app/sources/components/layout.ts` - Create configurable layout
3. `/workspace/packages/happy-app/sources/app/(app)/settings/general.tsx` (or similar) - Add settings UI

## Testing Plan

1. Unit tests for layout calculations with custom settings
2. Integration tests for settings UI interactions
3. Manual testing to verify layout updates when settings change

## Estimated Timeline

- Step 1: 1 hour
- Step 2: 2 hours
- Step 3: 3 hours (updating ~30 components)
- Step 4: 2 hours
- Testing: 2 hours
