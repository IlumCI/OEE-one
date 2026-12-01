const { chromium } = require('playwright');
(async () => {
  const b = await chromium.launch();
  for (const [name, vp, hash, wait] of [['o_early', {width: 1440, height: 900}, '#origin', 2000], ['o_late', {width: 1440, height: 900}, '#origin', 14000],
                                        ['o_phone', {width: 390, height: 844}, '#origin', 14000], ['cycle', {width: 1440, height: 900}, '', 23500]]) {
    const p = await b.newPage({ viewport: vp, deviceScaleFactor: 1 });
    const errs = []; p.on('pageerror', e => errs.push(e.message)); p.on('console', m => m.type()==='error' && errs.push(m.text()));
    await p.clock.install({ time: 0 });
    await p.goto('file:///home/user/OEE-one/site/index.html' + hash);
    await p.waitForTimeout(500);
    await p.clock.runFor(wait);
    await p.waitForTimeout(300);
    await p.screenshot({ path: `${__dirname}/${name}.png` });
    console.log(name, errs);
  }
  await b.close();
})();
