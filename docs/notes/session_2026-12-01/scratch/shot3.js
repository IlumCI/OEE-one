const { chromium } = require('playwright');
(async () => {
  const b = await chromium.launch();
  for (const [name, vp, hash, wait] of [['m1', {width: 1440, height: 900}, '#map', 5000], ['m2', {width: 1440, height: 900}, '#map', 9000],
      ['m3', {width: 1440, height: 900}, '#map', 13000], ['m4', {width: 1440, height: 900}, '#map', 19500], ['mp', {width: 390, height: 844}, '#map', 13000],
      ['cyc', {width: 1440, height: 900}, '', 22000]]) {
    const p = await b.newPage({ viewport: vp, deviceScaleFactor: 1 });
    const errs = []; p.on('pageerror', e => errs.push(e.message)); p.on('console', m => m.type()==='error' && errs.push(m.text()));
    await p.clock.install({ time: 0 });
    await p.goto('file:///home/user/OEE-one/site/index.html' + hash);
    await p.waitForTimeout(800);
    await p.clock.runFor(wait);
    await p.waitForTimeout(300);
    await p.screenshot({ path: `${__dirname}/${name}.png` });
    console.log(name, errs, await p.evaluate(() => document.documentElement.className));
  }
  await b.close();
})();
