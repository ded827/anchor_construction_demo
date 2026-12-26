from playwright.sync_api import sync_playwright
from pathlib import Path
with sync_playwright() as s:
 b=s.chromium.launch(executable_path=__import__('os').getenv('CHROMIUM'),args=['--no-sandbox'])
 p=b.new_page(viewport={'width':1280,'height':900})
 p.on('pageerror',lambda e:print(e))
 p.set_default_timeout(5000)
 p.goto(Path('public/index.html').resolve().as_uri())
 def click(t):p.get_by_text(t,exact=True).first.click()
 p.wait_for_selector('aside')
 p.screenshot(path='../SiteLedger.png')
 click('Job Cost')
 for t in ['$891,064.40','$93,603','$45,380','$48,223','10.5%','-$427']:assert t in p.inner_text('body'),t
 click('Daily Report');p.fill('#date','2026-12-24')
 p.locator('.tile').nth(4).click();p.fill('#n4_0','200');p.fill('#n4_1','200');p.fill('#n4_2','8')
 assert '$5,960' in p.inner_text('aside')
 p.click('aside button');assert '2 unread' in p.inner_text('body')
 click('Open report →');assert '$5,960' in p.inner_text('main')
 p.reload();click('Report History');assert '$5,960' in p.inner_text('main')
 click('Start with no reports');click('Undo');click('Report History');assert '$5,960' in p.inner_text('main')
 click('Dark mode');click('Daily Report')
 for w in (390,768,1024,1280):
  p.set_viewport_size({'width':w,'height':920})
  for i in range(4):
   p.evaluate('go('+str(i)+')')
   assert p.evaluate('document.documentElement.scrollWidth')<=w,(i,w)
 p.get_by_text('Reset demo data').click();click('Job Cost');assert '$48,223' in p.inner_text('main')
 print('Passed')
