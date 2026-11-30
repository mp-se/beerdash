import { describe, it, expect } from 'vitest'
import { mount } from '@vue/test-utils'
import AboutView from '../AboutView.vue'

describe('AboutView', () => {
  it('renders title and links to the project', () => {
    const wrapper = mount(AboutView)
    expect(wrapper.text()).toContain('About - BeerDash')
    expect(wrapper.find('a').attributes('href')).toContain('mp-se/beerdash')
  })
})
