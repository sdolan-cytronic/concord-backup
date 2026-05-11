const __vite__mapDeps=(i,m=__vite__mapDeps,d=(m.f||(m.f=["assets/motion-vG83vaJu.js","assets/react-Bajhj5dR.js","assets/FeatureFlagsContext-CTsChN9v.js","assets/RyuBreak-BT2UuBal.js","assets/react-dom-CE97r3rq.js","assets/jsx-runtime-QgZyJbn2.js","assets/motion-tl8nT32H.js","assets/emotion-is-prop-valid.esm-C42dJWWm.js","assets/sendMessage-CEp4NUjS.js"])))=>i.map(i=>d[i]);
import{s as e,t}from"./react-Bajhj5dR.js";import{$n as n,K as r,M as i,Xn as a,Zn as o,h as s,kt as c,o as l,t as u}from"./RyuBreak-BT2UuBal.js";import{t as d}from"./jsx-runtime-QgZyJbn2.js";import{i as f,t as p}from"./RyuProvider-B-AKwkiG.js";import{n as m,r as h}from"./emotion-is-prop-valid.esm-C42dJWWm.js";import{t as g,v as _,z as v}from"./segmentTrack-pNMeys8c.js";import"./react-dom-CE97r3rq.js";import{t as y}from"./RyuFlexStack-Cok-4aGx.js";import{t as b}from"./client-SziltE43.js";import{t as x}from"./sendMessage-CEp4NUjS.js";import{n as S}from"./logger-xTt4DNC0.js";import{n as ee}from"./browserExtensionConfig-BSnY2Ipy.js";import"./merchants-BOSCFub9.js";import{t as te}from"./getAppConfig-BSyVljqk.js";var C=d();m();function w(e){return(0,C.jsx)(a,{...e,shouldForwardProp:ne})}var ne=(e,t)=>typeof t==`string`?h(e):!0,T=b(),E=e(t(),1),re=`__ramp-extension-fonts`,ie=`
@font-face {
  font-family: '__RampLausanne';
  font-weight: 300;
  font-style: normal;
  font-display: swap;
  src: url('https://assets.ramp.com/fonts/lausanne/lausanne-300/TWKLausanne-300.woff2') format('woff2'),
    url('https://assets.ramp.com/fonts/lausanne/lausanne-300/TWKLausanne-300.woff') format('woff');
}
@font-face {
  font-family: '__RampLausanne';
  font-weight: 400;
  font-style: normal;
  font-display: swap;
  src: url('https://assets.ramp.com/fonts/lausanne/lausanne-400/TWKLausanne-400.woff2') format('woff2'),
    url('https://assets.ramp.com/fonts/lausanne/lausanne-400/TWKLausanne-400.woff') format('woff');
}
@font-face {
  font-family: '__RampLausanne';
  font-weight: 700;
  font-style: normal;
  font-display: swap;
  src: url('https://assets.ramp.com/fonts/lausanne/lausanne-700/TWKLausanne-700.woff2') format('woff2'),
    url('https://assets.ramp.com/fonts/lausanne/lausanne-700/TWKLausanne-700.woff') format('woff');
}
`;function ae(){let e=16/parseFloat(getComputedStyle(document.documentElement).fontSize);return`
:host {
  all: initial;
  font-family: '__RampLausanne', Inter, Roboto, Arial, sans-serif;
}

:host > * {
  ${e===1?``:`zoom: ${e};`}
  font-weight: 300;
  font-family: inherit !important;
}
`}function oe(){if(document.getElementById(re))return;let e=document.createElement(`style`);e.id=re,e.textContent=ie,document.head.appendChild(e)}function D(e){oe();let t=document.createElement(`style`);t.textContent=ae(),e.prepend(t)}function O(){return new Promise(e=>{document.readyState===`loading`?window.addEventListener(`DOMContentLoaded`,()=>e(),{once:!0}):e()})}var se=/(^|[\s_-])(shipping|delivery|ship[\s_-]?to|deliver[\s_-]?to)(?=[A-Z]|[\s_-]|$)/i,ce=/(^|[\s_-])(billing|payment|bill[\s_-]?to|pay(ment)?[\s_-]?address)(?=[A-Z]|[\s_-]|$)/i,k=/(^|[\s_-])(gift[\s_-]?card|giftcard|gc[\s_-]?card|promo[\s_-]?code|voucher|coupon)(?=[A-Z]|[\s_-]|$)/i,le=/(cardholder|name\s*on\s*card)/i;function ue(e){let t=[];e.id&&t.push(e.id),e.className&&typeof e.className==`string`&&t.push(e.className);let n=e.getAttribute(`data-section`);n&&t.push(n);let r=e.getAttribute(`data-di-form-id`);r&&t.push(r);let i=e.querySelector(`:scope > legend`);return i?.textContent&&t.push(i.textContent),e.querySelectorAll(`:scope > h1, :scope > h2, :scope > h3, :scope > h4, :scope > h5, :scope > h6`).forEach(e=>{e.textContent&&t.push(e.textContent)}),e.querySelectorAll(`:scope > label`).forEach(e=>{e.textContent&&t.push(e.textContent)}),t.join(` `)}function A(e){return se.test(e)?`shipping`:ce.test(e)?`billing`:null}function j(e){let t=e.getAttribute(`autocomplete`)||``,n=A(t);if(n)return S.debug(`Address field: ${n} autocomplete`,{autocomplete:t}),n===`billing`;let r=e.getAttribute(`name`)||``,i=e.getAttribute(`id`)||``,a=A(r)||A(i);if(a)return S.debug(`Address field: ${a} pattern in name/id`,{name:r,id:i}),a===`billing`;let o=e.parentElement,s=0;for(;o&&s<10;){let e=ue(o),t=A(e);if(t)return S.debug(`Address field: ${t} context in parent`,{parentTag:o.tagName,parentId:o.id,contextText:e.slice(0,100)}),t===`billing`;o=o.parentElement,s++}return S.debug(`Address field rejected: no billing context found`,{tagName:e.tagName,name:r,id:i}),!1}var M={cardNumber:[`input[autocomplete="cc-number"]`,`input[autocomplete="credit-card-number"]`,`input[name*="cardnumber" i]`,`input[name*="card-number" i]`,`input[name*="card_number" i]`,`input[name*="ccnumber" i]`,`input[id*="cardnumber" i]`,`input[id*="card-number" i]`,`input[id*="card_number" i]`,`input[id*="credit-card" i]`,`input[data-elements-stable-field-name="cardNumber"]`,`input[placeholder*="card number" i]`],expiry:[`input[autocomplete="cc-exp"]`,`input[name*="expir" i]`,`input[name*="exp-date" i]`,`input[name*="expdate" i]`,`input[id*="expir" i]`,`input[id*="expiration" i]`,`input[formcontrolname*="expir" i]`,`input[placeholder*="MM/YY" i]`,`input[placeholder*="MM / YY" i]`,`input[placeholder*="MM/YYYY" i]`],expiryMonth:[`input[autocomplete="cc-exp-month"]`,`select[autocomplete="cc-exp-month"]`,`select[name*="month" i]`,`input[name*="exp_month" i]`,`input[name*="expMonth" i]`,`input[name*="exp-month" i]`,`select[id*="month" i]`],expiryYear:[`input[autocomplete="cc-exp-year"]`,`select[autocomplete="cc-exp-year"]`,`select[name*="year" i]`,`input[name*="exp_year" i]`,`input[name*="expYear" i]`,`input[name*="exp-year" i]`,`select[id*="year" i]`],cvv:[`input[autocomplete="cc-csc"]`,`input[name*="cvv" i]`,`input[name*="cvc" i]`,`input[name*="csc" i]`,`input[name*="security" i]`,`input[name*="securityCode" i]`,`input[name*="security-code" i]`,`input[id*="cvv" i]`,`input[id*="cvc" i]`,`input[placeholder*="CVV" i]`,`input[placeholder*="CVC" i]`,`input[placeholder*="Security" i]`],cardholderName:[`input[autocomplete="cc-name"]`,`input[name*="cardholder" i]`,`input[name*="card-holder" i]`,`input[name*="cardHolder" i]`,`input[name*="name-on-card" i]`,`input[name*="nameOnCard" i]`,`input[name*="ccname" i]`,`input[id*="cardholder" i]`,`input[placeholder*="name on card" i]`,`input[placeholder*="cardholder" i]`],address1:[`input[autocomplete="billing address-line1"]`,`input[autocomplete="address-line1"]`,`input[name*="address1" i]`,`input[name*="address_1" i]`,`input[name*="addressLine1" i]`,`input[name*="addressLineOne" i]`,`input[name*="street" i]`,`input[name*="billing-address" i]`,`input[id*="address1" i]`,`input[id*="addressLineOne" i]`,`input[id*="street" i]`],city:[`input[autocomplete="billing address-level2"]`,`input[autocomplete="address-level2"]`,`input[name*="city" i]`,`input[name*="locality" i]`,`input[id*="city" i]`],state:[`input[autocomplete="billing address-level1"]`,`select[autocomplete="billing address-level1"]`,`input[autocomplete="address-level1"]`,`select[autocomplete="address-level1"]`,`input[name*="state" i]`,`select[name*="state" i]`,`input[name*="province" i]`,`select[name*="province" i]`,`input[name*="region" i]`,`select[name*="region" i]`,`input[id*="state" i]`,`select[id*="state" i]`],postalCode:[`input[autocomplete="billing postal-code"]`,`input[autocomplete="postal-code"]`,`input[name*="zip" i]`,`input[name*="postal" i]`,`input[name*="postcode" i]`,`input[id*="zip" i]`,`input[id*="postal" i]`],email:[`input[autocomplete="email"]`,`input[type="email"]`,`input[name*="email" i]`,`input[id*="email" i]`],phone:[`input[autocomplete="tel"]`,`input[type="tel"]`,`input[name*="phone" i]`,`input[name*="telephone" i]`,`input[id*="phone" i]`]};function N(e,t){for(let n of e){let e=document.querySelectorAll(n);for(let n of e)if(n&&P(n)){if(t&&!t(n))continue;return n}}return null}function de(e){let t=e.getAttribute(`name`)||``,n=e.getAttribute(`id`)||``,r=e.getAttribute(`data-at`)||``,i=[t,n,r,e.getAttribute(`placeholder`)||``,e.getAttribute(`aria-label`)||``];for(let e of i)if(k.test(e))return S.debug(`Skipping gift card input`,{name:t,id:n,dataAt:r}),!0;let a=e.parentElement,o=0;for(;a&&o<5;){let e=ue(a);if(k.test(e))return S.debug(`Skipping input in gift card context`,{name:t,id:n,parentContext:e.slice(0,100)}),!0;let r=a.getAttribute(`data-accordion-component`);if(r===`AccordionItem`||r===`AccordionItemPanel`){let e=r===`AccordionItem`?a:a.closest(`[data-accordion-component="AccordionItem"]`);if(e){let r=e.querySelector(`[data-accordion-component="AccordionItemButton"], [data-accordion-component="AccordionItemHeading"]`);if(r?.textContent&&k.test(r.textContent))return S.debug(`Skipping input in gift card accordion`,{name:t,id:n,accordionText:r.textContent.slice(0,100)}),!0}}a=a.parentElement,o++}return!1}function P(e){let t=window.getComputedStyle(e);if(t.display===`none`||t.visibility===`hidden`)return!1;if(e.getAttribute(`aria-hidden`)===`true`)return S.debug(`Skipping aria-hidden input`,{name:e.getAttribute(`name`),id:e.id}),!1;let{className:n}=e;if(typeof n==`string`&&/\bautofill-field\b/i.test(n))return S.debug(`Skipping browser autofill trap field`,{name:e.getAttribute(`name`),id:e.id,className:n}),!1;let r=e.getBoundingClientRect();if(r.width>0||r.height>0){let t=e instanceof HTMLSelectElement?18:24;if(r.height<t)return S.debug(`Skipping input with insufficient height`,{name:e.getAttribute(`name`),id:e.id,height:r.height,minimumHeight:t}),!1}if(e.offsetParent===null){let t=e;for(;t;){if(window.getComputedStyle(t).display===`none`)return!1;t=t.parentElement}return!0}return!0}function fe(e){let t=document.querySelectorAll(`label`);for(let n of t){let t=n.textContent?.trim();if(!t||!e.test(t))continue;let r=n.getAttribute(`for`);if(r){let e=document.getElementById(r);if(e&&e.tagName===`INPUT`&&P(e))return e}let i=n.querySelector(`input`);if(i&&P(i))return i}return null}function F(){return N(M.cardNumber,e=>!de(e))}function pe(){return N(M.expiry)}function me(){return N(M.expiryMonth)}function he(){return N(M.expiryYear)}function ge(){return N(M.cvv,e=>!de(e))}function _e(){return N(M.cardholderName)||fe(le)}function ve(){return N(M.address1,j)}function ye(){return N(M.city,j)}function be(){return N(M.state,j)}function xe(){return N(M.postalCode,j)}async function Se(e){let t=F();t&&(L(t,e.pan.replace(/\s/g,``)),S.info(`Autofill successful`,{hostname:window.location.hostname}));let n=pe();if(n)L(n,e.expiry);else{let[t,n]=e.expiry.split(`/`),r=me(),i=he();r&&t&&I(r,[t,String(Number(t))]),i&&n&&I(i,[n,n.length===2?`20${n}`:n.slice(2)])}await new Promise(e=>setTimeout(e,100));let r=ge();r&&L(r,e.cvv);let i=_e();if(i&&L(i,e.cardholderName),e.billingAddress){let{address1:t,city:n,state:r,postalCode:i}=e.billingAddress,a=ve();a&&t&&L(a,t);let o=ye();o&&n&&L(o,n);let s=be();s&&r&&L(s,r);let c=xe();c&&i&&L(c,i)}}function I(e,t){if(e instanceof HTMLSelectElement){let n=new Set(Array.from(e.options).map(e=>e.value)),r=t.find(e=>n.has(e));r&&L(e,r)}else L(e,t[0])}function L(e,t){if(!(!e||!t)){if(e.focus(),e instanceof HTMLInputElement){let n=t.at(0);if(n){let t=n.match(/[0-9]/)?`Digit${n}`:`Key${n.toUpperCase()}`;for(let r of[`keydown`,`keypress`,`keyup`])e.dispatchEvent(new KeyboardEvent(r,{bubbles:!0,cancelable:!0,key:n,code:t,keyCode:n.charCodeAt(0),which:n.charCodeAt(0)}))}e.value=t,e.dispatchEvent(new InputEvent(`input`,{bubbles:!0,cancelable:!0,inputType:`insertText`,data:t})),e.dispatchEvent(new Event(`change`,{bubbles:!0})),e.blur(),e.focus(),e.value=t,e.dispatchEvent(new InputEvent(`input`,{bubbles:!0,cancelable:!0,inputType:`insertText`,data:t})),e.dispatchEvent(new Event(`change`,{bubbles:!0})),e.dispatchEvent(new Event(`blur`,{bubbles:!0}))}else if(e instanceof HTMLSelectElement){let n=e;n.value=t,n.dispatchEvent(new Event(`input`,{bubbles:!0})),n.dispatchEvent(new Event(`change`,{bubbles:!0})),n.dispatchEvent(new Event(`blur`,{bubbles:!0})),n.dispatchEvent(new Event(`select`,{bubbles:!0}))}}}var R=`ramp-autofill-complete`;chrome.runtime.onMessage.addListener((e,t,n)=>{if(e.type!==`AUTOFILL_CARD`)return!1;S.debug(`Received AUTOFILL_CARD message`);let r=e.payload;return Se(r).then(()=>{window.dispatchEvent(new CustomEvent(R)),chrome.runtime.sendMessage({type:`AUTOFILL_COMPLETE`}).catch(()=>{}),n({success:!0})}),!0});async function Ce(){return new Promise(e=>{chrome.storage.local.get([`currentIdentity`,`rampBusinessId`],t=>{e(!!t.currentIdentity&&!!t.rampBusinessId)})})}async function we(){return!(!await Ce()||(await x(`CHECK_SCOPE_EXPIRED`,{scope:`default`})).data?.expired)}function Te(e){let[t,n]=(0,E.useState)(!1),[r,i]=(0,E.useState)(!1);return(0,E.useEffect)(()=>{let e=()=>{n(!1),i(!0)};return window.addEventListener(R,e),()=>window.removeEventListener(R,e)},[]),(0,E.useEffect)(()=>{let e=e=>{e.type===`AUTOFILL_STARTED`&&n(!0)};return chrome.runtime.onMessage.addListener(e),()=>chrome.runtime.onMessage.removeListener(e)},[]),(0,E.useEffect)(()=>{if(!r)return;let e=setTimeout(()=>{i(!1)},1500);return()=>clearTimeout(e)},[r]),(0,E.useEffect)(()=>{if(!t)return;let e=setTimeout(()=>{n(!1),S.warn(`Autofill timed out`)},2e4);return()=>clearTimeout(e)},[t]),(0,C.jsx)(`div`,{style:{position:`absolute`,right:8,top:`50%`,transform:`translateY(-50%)`,zIndex:1e3},children:(0,C.jsx)(s,{size:`xs`,variant:`prime`,color:r?`constructive`:`primary`,hideLabel:!0,iconType:r?`check`:`ramp`,loading:t,disabled:t,onClick:a})});async function a(){if(S.debug(`Button clicked`,{isLoading:t}),t){S.debug(`Ignoring click - already loading`);return}let e=await we();if(S.debug(`Auth check result`,{isAuthenticated:e}),!e){S.debug(`Not authenticated, opening popup`),x(`SIGN_OUT`,{reason:`expired_default_scope`}).then(()=>x(`OPEN_POPUP`,{route:`/autofill`}));return}S.info(`Autofill button clicked`,{hostname:window.location.hostname,source:`content`}),g(`Chrome Extension Autofill Button Clicked`,{source:`content`,hostname:window.location.hostname}),x(`OPEN_POPUP`,{route:`/autofill`})}}function Ee(e){let t={height:e.getBoundingClientRect().height,width:e.getBoundingClientRect().width},n=e.style.paddingRight,r=e.style.width,i=document.createElement(`div`),o=e.parentElement?getComputedStyle(e.parentElement).display:``,s=`inline-block`,c=``;o.includes(`flex`)?(s=`flex`,c=`flex: 1 1 auto; min-width: 0;`):o.includes(`grid`)&&(s=`grid`),i.style.cssText=`position: relative; display: ${s}; ${c} width: 100%; height: 100%;`,e.parentNode?.insertBefore(i,e),i.appendChild(e);let l=e.getBoundingClientRect();if(t.height!==l.height||t.width!==l.width)return i.replaceWith(e),e.style.paddingRight=n,e.style.width=r,S.debug(`Wrapper changed input dimensions, reverting`),null;let u=document.createElement(`div`),d=getComputedStyle(e),m=parseFloat(d.marginTop)||0,h=parseFloat(d.marginBottom)||0,g=i.getBoundingClientRect().height-m-h;u.style.cssText=`position: absolute; top: ${m}px; left: 0; width: 100%; height: ${g}px; pointer-events: none;`,i.appendChild(u);let v=u.attachShadow({mode:`closed`});D(v);let y=document.createElement(`div`);y.style.cssText=`pointer-events: auto;`,f({appRootElement:y}),v.appendChild(y);let b=(0,T.createRoot)(y),x=()=>{b.unmount(),u.remove()};return b.render((0,C.jsx)(a,{target:v,children:(0,C.jsx)(p,{theme:`ryu-light`,motionConfig:{features:()=>_(async()=>{let{ryuMotionFeatures:e}=await import(`./motion-vG83vaJu.js`);return{ryuMotionFeatures:e}},__vite__mapDeps([0,1,2,3,4,5,6,7,8])).then(({ryuMotionFeatures:e})=>e)},children:(0,C.jsx)(Te,{onDismiss:x})})})),x}function z(){let e=F();if(!e?.dataset?.rampInjected&&e){S.debug(`Found card number input, injecting button`);let t=Ee(e);if(!t){e.dataset.rampInjected=`failed`;return}e.dataset.rampInjected=`true`,x(`DETECT_RECOMMENDED_CARD`);let n=new MutationObserver(()=>{document.contains(e)||(t(),n.disconnect())});n.observe(document.body,{childList:!0,subtree:!0});let r=parseInt(getComputedStyle(e).paddingRight,10)||0;e.style.paddingRight=`${Math.max(r,90)}px`}}function De(){z();let e;new MutationObserver(()=>{clearTimeout(e),e=window.setTimeout(z,100)}).observe(document.body,{childList:!0,subtree:!0})}async function Oe(){if(window.location.protocol!==`https:`){S.debug(`Autofill skipped: not HTTPS`);return}let e=await ee();if(!e){S.debug(`Autofill disabled`,{userEnabled:e});return}S.debug(`Autofill enabled, looking for card input to inject`),await O(),De()}var B=2147483647;function ke(e){return(0,C.jsxs)(C.Fragment,{children:[(0,C.jsx)(je,{}),(0,C.jsxs)(Ae,{children:[(0,C.jsxs)(l,{size:`m`,children:[(0,C.jsx)(v,{justifyContent:`center`,children:(0,C.jsxs)(`svg`,{width:`70`,height:`70`,viewBox:`0 0 96 96`,fill:`none`,xmlns:`http://www.w3.org/2000/svg`,children:[(0,C.jsx)(`path`,{d:`M45.3993 22.523C46.5528 20.5169 49.4472 20.5169 50.6007 22.523L79.9151 73.5046C81.0651 75.5046 79.6215 78 77.3144 78H18.6856C16.3785 78 14.9349 75.5046 16.0849 73.5046L45.3993 22.523Z`,stroke:`#1A1919`,strokeWidth:`2.15`,strokeLinejoin:`round`}),(0,C.jsx)(`path`,{d:`M37.5917 12.0236C42.2081 3.99212 53.7919 3.99213 58.4084 12.0236L92.8842 72.0026C97.4866 80.0096 91.7089 90 82.4758 90H13.5242C4.29111 90 -1.4866 80.0096 3.11581 72.0026L37.5917 12.0236Z`,stroke:`#1A1919`,strokeWidth:`2.15`}),(0,C.jsx)(`path`,{d:`M48 42L48 53.773L48 57.4832`,stroke:`#1A1919`,strokeWidth:`2.15`,strokeLinecap:`round`,strokeLinejoin:`round`}),(0,C.jsx)(`path`,{d:`M48 65.3496L48 67.5009`,stroke:`#1A1919`,strokeWidth:`2.15`,strokeLinecap:`round`})]})}),(0,C.jsx)(i.h2,{size:`s`,align:`center`,children:e.title}),(0,C.jsx)(i.p,{align:`center`,size:`s`,children:e.description}),(0,C.jsx)(i.p,{color:`hushed`,align:`center`,size:`s`,children:`Detected by the Ramp Chrome extension`}),(0,C.jsx)(u,{size:`xs`})]}),(0,C.jsxs)(y,{gapSize:`s`,children:[(0,C.jsx)(s,{size:`m`,href:`https://app.ramp.com`,variant:`prime`,fullWidth:!0,children:`Open app.ramp.com`}),e.unsafeProceedAnyway&&e.unsafeClose&&(0,C.jsx)(s,{size:`s`,variant:`lean`,fullWidth:!0,onClick:e.unsafeClose,children:`Proceed anyways`})]})]})]})}var Ae=o.div`
  position: fixed;
  top: 50%;
  left: 50%;
  transform: translate(-50%, -50%);
  z-index: ${({theme:e})=>e.ryuStackingLevels.modal};

  max-width: 95vw;
  width: 25rem;
  padding: 1.5rem;
  border: 1px solid rgb(222, 222, 204);
  background-color: rgb(255, 255, 255);
  color: rgb(46, 46, 39);
  box-shadow: rgb(222 222 204 / 60%) 0px 0.3125rem 1rem;
`,je=o.div`
  position: fixed;
  inset: 0;
  width: 100%;
  height: 100%;
  background-color: rgba(244, 243, 239, 0.8);
  z-index: ${({theme:e})=>e.ryuStackingLevels.modal};
`;function Me({isKnownPhish:e}){let[t,n]=(0,E.useState)(!1);if(t)return null;let i=e?`alert`:`warning`;return(0,C.jsxs)(Ne,{children:[i===`alert`&&(0,C.jsx)(ke,{title:`Suspicious site detected`,description:`This site is impersonating Ramp to steal your login credentials. For your safety, we’ve blocked access.`}),i===`warning`&&(0,C.jsx)(ke,{title:`This site may be unsafe`,description:(0,C.jsxs)(C.Fragment,{children:[`Proceed to this site? `,(0,C.jsx)(r,{href:location.href,children:location.origin}),` may be unsafe and could be impersonating Ramp.`]}),unsafeProceedAnyway:!0,unsafeClose:()=>n(!0)})]})}var Ne=o.div`
  position: relative;
  z-index: ${({theme:e})=>e.ryuStackingLevels.modal};
  color: ${({theme:e})=>e.ryuColors.darkestShade};
`,Pe=[`localhost`,`ramp.com`,`billpay.com`],Fe=[`.billpay.com`,`.ramp.com`,`.rampgov.com`,`.ramp.engineering`,`.ramp.builders`,`--ramp-web.netlify.app`,`.web-8r7.pages.dev`,`.ryu-e3d.pages.dev`,`.web-qa.pages.dev`,`.akuma.pages.dev`,`.web-docs-1bg.pages.dev`,`.design-1fo.pages.dev`,`.ramp-api-docs-internal.pages.dev`,`.ramp-api-docs.pages.dev`,`.ramp-internal-qa.pages.dev`,`.chooseyourownadventure-bmn.pages.dev`,`.ramp-business-corporation.workers.dev`];function Ie(){let{hostname:e}=location;return Pe.includes(e)?!0:Fe.some(t=>e.endsWith(t))}async function Le(){if(window.top!==window.self||Ie())return;await O();let e=await Be(),t=He();if(e||t){S.warn(`Phishing detected on initial load`,{isKnownPhish:e,looksLikeClone:t,url:window.location.href}),t&&Ue(),We(e);return}ze()}var Re=!1;function ze(){let e,t=new MutationObserver(()=>{Re||(clearTimeout(e),e=window.setTimeout(()=>{He()&&(Re=!0,t.disconnect(),S.warn(`Phishing detected via MutationObserver`,{url:window.location.href}),Ue().then(e=>{We(e)}))},100))});t.observe(document.body,{childList:!0,subtree:!0})}async function Be(){try{return Ve((await x(`GET_PHISHING_DOMAINS`)).data?.domains??[])}catch{return!1}}function Ve(e){let{hostname:t,pathname:n}=location,r=t.split(`.`),i=r.length>=2?`${r.at(-2)}.${r.at(-1)}`:t,a=n.split(`/`).find(Boolean)??``;return[t,`www.${t}`,t.replace(/^www\./,``),i,`www.${i}`,a?`${t}/${a}`:t,a?`${i}/${a}`:i].filter((e,t,n)=>n.indexOf(e)===t).some(t=>e.includes(t))}function He(){if(document.querySelector(`[class^="Ryu"]`)===null)return!1;let e=document.title.includes(`Ramp`)||document.title.includes(`Sign In`),t=document.body.textContent?.includes(`Sign in to Ramp`)??!1;return e||t}async function Ue(){try{return(await x(`NOTIFY_PHISHING_DOMAIN`,{domain:location.href})).data?.is_known_phish??!1}catch{return!1}}function We(e){S.debug(`Phishing Detection: Mounting UI`);let t=document.createElement(`ramp-container`);t.setAttribute(`id`,`ramp-chrome-x-root`),t.style.cssText=`position: fixed; top: 0; left: 0; z-index: ${B};`;let n=document.createElement(`style`);n.textContent=`
    @media print {
      #ramp-chrome-x-root {
        display: none !important;
      }
    }
  `,document.head.appendChild(n),document.body.appendChild(t);let r=t.attachShadow({mode:`closed`});r&&D(r);let i=document.createElement(`section`);r.appendChild(i);let o=document.createElement(`div`);i.appendChild(o),(0,T.createRoot)(o).render((0,C.jsx)(a,{target:i,children:(0,C.jsx)(w,{children:(0,C.jsx)(p,{theme:`ryu-light`,motionConfig:{features:()=>_(async()=>{let{ryuMotionFeatures:e}=await import(`./motion-vG83vaJu.js`);return{ryuMotionFeatures:e}},__vite__mapDeps([0,1,2,3,4,5,6,7,8])).then(({ryuMotionFeatures:e})=>e)},children:(0,C.jsx)(Me,{isKnownPhish:e})})})}))}var V=`0.5rem`,H=`0.75rem`,U=`2.75rem`,Ge=`4.5rem`;function Ke({merchantName:e,currentStep:t,totalSteps:n,onSkip:r}){let[i,a]=(0,E.useState)(!1),o=qe(),c=!i;return(0,C.jsxs)(C.Fragment,{children:[(0,C.jsxs)(Je,{children:[(0,C.jsx)(Ye,{children:(0,C.jsx)(it,{type:`ramp-logo`,size:`xl`})}),(0,C.jsxs)(W,{size:`s`,color:`hushed`,children:[t,` of `,n]})]}),(0,C.jsxs)(Xe,{children:[(0,C.jsx)(Ze,{$hasFavicon:c,children:c?(0,C.jsx)(Qe,{src:o,alt:e,onError:()=>a(!0)}):e.charAt(0)}),(0,C.jsxs)($e,{children:[(0,C.jsx)(W,{fontWeight:`bold`,children:e}),(0,C.jsx)(W,{size:`s`,color:`hushed`,children:`Log in below and we'll grab receipts automatically`})]}),(0,C.jsx)(s,{variant:`lean`,onClick:r,children:`Skip`})]}),(0,C.jsx)(et,{$side:`left`}),(0,C.jsx)(et,{$side:`right`}),(0,C.jsx)(tt,{$side:`left`}),(0,C.jsx)(tt,{$side:`right`}),(0,C.jsx)(nt,{}),(0,C.jsx)(rt,{$side:`left`}),(0,C.jsx)(rt,{$side:`right`})]})}function qe(){let e=document.querySelector(`link[rel="apple-touch-icon"]`);if(e?.href)return e.href;let t=document.querySelector(`link[rel="icon"][sizes="192x192"], link[rel="icon"][sizes="128x128"], link[rel="icon"][sizes="96x96"]`);return t?.href?t.href:`https://www.google.com/s2/favicons?domain=${new URL(window.location.href).hostname.split(`.`).slice(-2).join(`.`)}&sz=128`}var Je=o.div`
  position: fixed;
  top: 0;
  left: 0;
  right: 0;
  height: ${U};
  background: ${({theme:e})=>e.ryuBrandColors.background.spring};
  z-index: ${B};
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 0 1rem;
  box-sizing: border-box;
`,Ye=o.div`
  display: flex;
  align-items: center;
  gap: 0.5rem;
`,Xe=o.div`
  position: fixed;
  top: ${U};
  left: ${V};
  right: ${V};
  height: ${Ge};
  background: ${({theme:e})=>e.ryuColors.lightestShade};
  z-index: ${B};
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 0 1.25rem;
  box-sizing: border-box;
  border-bottom: 1px solid #e8e8e8;
  border-radius: ${H} ${H} 0 0;
`,Ze=o.div`
  width: 2.5rem;
  height: 2.5rem;
  border-radius: 0.625rem;
  background: ${({$hasFavicon:e,theme:t})=>e?`transparent`:t.ryuColors.darkShade};
  color: white;
  display: flex;
  align-items: center;
  justify-content: center;
  font-size: 1.125rem;
  font-weight: 700;
  flex-shrink: 0;
  overflow: hidden;
`,Qe=o.img`
  width: 100%;
  height: 100%;
  object-fit: cover;
`,$e=o.div`
  flex: 1;
  min-width: 0;
  margin-left: 0.75rem;
`,et=o.div`
  position: fixed;
  top: ${U};
  left: ${({$side:e})=>e===`left`?V:`auto`};
  right: ${({$side:e})=>e===`right`?V:`auto`};
  width: ${H};
  height: ${H};
  background: ${({theme:e})=>e.ryuBrandColors.background.spring};
  z-index: ${B-1};
  pointer-events: none;
`,tt=o.div`
  position: fixed;
  top: ${U};
  left: ${({$side:e})=>e===`left`?`0`:`auto`};
  right: ${({$side:e})=>e===`right`?`0`:`auto`};
  bottom: 0;
  width: ${V};
  background: ${({theme:e})=>e.ryuBrandColors.background.spring};
  z-index: ${B};
  pointer-events: none;
`,nt=o.div`
  position: fixed;
  bottom: 0;
  left: 0;
  right: 0;
  height: ${V};
  background: ${({theme:e})=>e.ryuBrandColors.background.spring};
  z-index: ${B};
  pointer-events: none;
`,rt=o.div`
  position: fixed;
  bottom: ${V};
  left: ${({$side:e})=>e===`left`?V:`auto`};
  right: ${({$side:e})=>e===`right`?V:`auto`};
  width: ${H};
  height: ${H};
  z-index: ${B};
  pointer-events: none;
  background: ${({$side:e,theme:t})=>{let n=t.ryuBrandColors.background.spring;return e===`left`?`radial-gradient(circle at ${H} 0, transparent ${H}, ${n} ${H})`:`radial-gradient(circle at 0 0, transparent ${H}, ${n} ${H})`}};
`,it=o(c)`
  scale: 2;
  transform-origin: left center;
`,W=o(i.div)`
  font-family: inherit !important;
`,G=`ralph-login-banner-host`,at=116,ot=5,K=null,q=null,J=0,st=null;function ct(){window.top===window.self&&(S.debug(`[Ralph] Login banner listener registered`),chrome.runtime.onMessage.addListener(e=>{if(e.type===`SHOW_RALPH_LOGIN_BANNER`){let{merchantName:t,currentStep:n,totalSteps:r}=e;S.debug(`[Ralph] SHOW_RALPH_LOGIN_BANNER received`,{merchantName:t,currentStep:n,totalSteps:r}),st={merchantName:t,currentStep:n,totalSteps:r},n===1&&(J=0),O().then(()=>ut({merchantName:t,currentStep:n,totalSteps:r})).catch(e=>S.debug(`[Ralph] Login banner mount failed`,{error:String(e)}))}return!1}))}function lt({root:e,styleSlot:t,props:n}){let{merchantName:r,currentStep:i,totalSteps:o}=n;e.render((0,C.jsx)(a,{target:t,children:(0,C.jsx)(w,{target:t,children:(0,C.jsx)(p,{theme:`ryu-light`,motionConfig:{features:()=>_(async()=>{let{ryuMotionFeatures:e}=await import(`./motion-vG83vaJu.js`);return{ryuMotionFeatures:e}},__vite__mapDeps([0,1,2,3,4,5,6,7,8])).then(({ryuMotionFeatures:e})=>e)},children:(0,C.jsx)(Ke,{merchantName:r,currentStep:i,totalSteps:o,onSkip:()=>chrome.runtime.sendMessage({type:`SKIP_RALPH_LOGIN`})})})})}))}function ut({merchantName:e,currentStep:t,totalSteps:n},r){if(document.getElementById(G)){if(K&&q){lt({root:K,styleSlot:q,props:{merchantName:e,currentStep:t,totalSteps:n}});return}S.debug(`[Ralph] Login banner host exists without root/style slot, skipping`);return}try{(r?.isRemount??!1)||(J=0);let i=document.createElement(`div`);i.id=G,i.style.cssText=`position:fixed;top:0;left:0;z-index:2147483647`,document.body.appendChild(i);let a=i.attachShadow({mode:`closed`});D(a);let o=document.createElement(`body`);a.appendChild(o);let s=document.createElement(`section`);o.appendChild(s);let c=document.createElement(`div`);s.appendChild(c),f({appRootElement:c}),K=(0,T.createRoot)(c),q=s,lt({root:K,styleSlot:s,props:{merchantName:e,currentStep:t,totalSteps:n}});let l=document.createElement(`style`);l.textContent=`body, body * { font-family: "__RampLausanne", Inter, Roboto, Arial, sans-serif !important; }`,a.appendChild(l),dt(),ft({merchantName:e,currentStep:t,totalSteps:n})}catch(e){S.debug(`[Ralph] Login banner mount error`,{error:String(e)})}}function dt(){document.body.style.paddingTop=`${at}px`,document.body.style.paddingLeft=`8px`,document.body.style.paddingRight=`8px`,document.body.style.paddingBottom=`8px`}function ft(e){if(J>=ot)return;let t=new MutationObserver(()=>{!document.getElementById(G)&&document.body&&(J++,t.disconnect(),S.debug(`[Ralph] Login banner removed by page, re-mounting`,{guardRetries:J}),ut(st??e,{isRemount:!0}))});t.observe(document.body,{childList:!0})}var Y=1e4,X=300;function pt({label:e,description:t,merchantIds:n,onDismiss:r}){let[a,o]=(0,E.useState)(!1),l=(0,E.useRef)(null);function u(e){chrome.runtime.sendMessage({type:`SEGMENT_TRACK`,payload:{event:`Ralph Toast Interacted`,properties:{action:e,merchant_ids:n}}})}function d({shouldTrackDismiss:e=!1}={}){a||(e&&u(`dismissed`),o(!0),l.current=window.setTimeout(()=>{l.current=null,r?.()},X))}return(0,E.useEffect)(()=>()=>{l.current!==null&&window.clearTimeout(l.current)},[]),(0,C.jsxs)(vt,{$isDismissing:a,children:[(0,C.jsx)(Z,{children:(0,C.jsx)(s,{size:`xs`,variant:`standard`,hideLabel:!0,iconType:`x`,"aria-label":`Close`,onClick:()=>d({shouldTrackDismiss:!0})})}),(0,C.jsxs)(yt,{children:[(0,C.jsx)(bt,{children:(0,C.jsx)(c,{type:`ramp`})}),(0,C.jsxs)(v,{direction:`column`,alignItems:`flexStart`,gapSize:.5,children:[(0,C.jsxs)(v,{gapSize:`xs`,children:[(0,C.jsx)(St,{}),(0,C.jsx)(i.p,{size:`xs`,color:`warning`,children:e})]}),(0,C.jsx)(i.p,{size:`s`,children:t})]}),(0,C.jsx)(xt,{children:(0,C.jsx)(s,{variant:`prime`,size:`m`,iconRight:`link-external`,onClick:()=>{u(`clicked`),chrome.runtime.sendMessage({type:`PRESENT_RALPH_LOGIN`,payload:{merchantIds:n}}),d()},children:`Connect`})})]}),(0,C.jsx)(Ct,{children:(0,C.jsx)(wt,{})})]})}var Z=o.div`
  position: absolute;
  top: -0.25rem;
  left: -0.25rem;
  opacity: 0;
  transition: opacity 100ms ease;
  z-index: 1;
`,mt=X/Y*100,ht=n`
  from {
    opacity: 0;
    transform: translateY(-0.5rem);
  }

  ${mt}% {
    opacity: 1;
    transform: translateY(0);
  }

  ${100-mt}% {
    opacity: 1;
    transform: translateY(0);
  }

  to {
    opacity: 0;
    transform: translateY(-0.375rem);
  }
`,gt=n`
  from {
    opacity: 1;
    transform: translateY(0);
  }
  to {
    opacity: 0;
    transform: translateY(-0.375rem);
  }
`,_t=n`
  from {
    width: 100%;
  }
  to {
    width: 0%;
  }
`,vt=o.div`
  position: relative;
  animation: ${e=>e.$isDismissing?gt:ht}
    ${e=>e.$isDismissing?X:Y}ms ease-out
    forwards;
  width: 25rem;

  &:hover ${Z} {
    opacity: 1;
  }
`,yt=o.div`
  display: flex;
  align-items: center;
  gap: 0.75rem;
  background: ${({theme:e})=>e.ryuColors.emptyShade};
  border-radius: 999px;
  padding: 0.75rem 1rem;
  box-shadow:
    10px 16px 40px 0 rgba(0, 0, 0, 0.16),
    40px 60px 72px 0 rgba(0, 0, 0, 0.08),
    84px 124px 90px 0 rgba(0, 0, 0, 0.05);
`,bt=o.div`
  width: 2.5rem;
  height: 2.5rem;
  min-width: 2.5rem;
  border-radius: 50%;
  background: ${({theme:e})=>e.ryuColors.accent};
  display: flex;
  align-items: center;
  justify-content: center;
`,xt=o.div`
  display: flex; // fixes clipping issue on bestbuy.com
  border-radius: 999px;
  overflow: hidden;
  flex-shrink: 0;
`,St=o.span`
  width: 0.45rem;
  height: 0.45rem;
  min-width: 0.45rem;
  border-radius: 50%;
  background: ${({theme:e})=>e.ryuColors.warning};
`,Ct=o.div`
  margin-top: 0.175rem;
  margin-left: 1.5rem;
  margin-right: 1.5rem;
  height: 0.25rem;
  border-radius: 0.125rem;
`,wt=o.div`
  height: 100%;
  border-radius: 0.125rem;
  background: ${({theme:e})=>e.ryuColors.accent};
  border: 1px solid rgba(255, 255, 255, 0.5);
  animation: ${_t} ${Y}ms linear forwards;
`,Q;async function Tt({label:e,description:t,merchantIds:n}){if(window.top!==window.self||document.fullscreenElement)return!1;await O(),$();let r=document.createElement(`ramp-container`);r.setAttribute(`id`,`ramp-chrome-x-root`),r.style.cssText=`position: fixed; top: 16px; right: 16px; z-index: 2147483647; pointer-events: auto;`;let i=document.createElement(`style`);i.textContent=`
    @media print {
      #ramp-chrome-x-root {
        display: none !important;
      }
    }
  `,document.head.appendChild(i),document.body.appendChild(r);let o=r.attachShadow({mode:`closed`});D(o),Et(o);let s=document.createElement(`section`);o.appendChild(s);let c=document.createElement(`div`);s.appendChild(c),f({appRootElement:c});let l=(0,T.createRoot)(c);return l.render((0,C.jsx)(a,{target:s,children:(0,C.jsx)(w,{target:s,children:(0,C.jsx)(p,{theme:`ryu-light`,motionConfig:{features:()=>_(async()=>{let{ryuMotionFeatures:e}=await import(`./motion-vG83vaJu.js`);return{ryuMotionFeatures:e}},__vite__mapDeps([0,1,2,3,4,5,6,7,8])).then(({ryuMotionFeatures:e})=>e)},children:(0,C.jsx)(pt,{label:e,description:t,merchantIds:n,onDismiss:$})})})})),Q={container:r,printStyle:i,hideTimeoutId:window.setTimeout(()=>{$()},Y),root:l},!0}function $(){Q&&=(window.clearTimeout(Q.hideTimeoutId),Q.root.unmount(),Q.container.remove(),Q.printStyle.remove(),void 0)}function Et(e){let t=document.createElement(`style`);t.textContent=`
:host {
  all: initial;
  color-scheme: light;
}
`,e.appendChild(t)}chrome.runtime.onMessage.addListener((e,t,n)=>e.type===`PING_CONTENT_SCRIPT`?(n({loaded:!0}),!0):e.type===`SHOW_TOAST`?((async()=>{try{n({shown:await Tt({label:e.payload?.label,description:e.payload?.description??``,merchantIds:e.payload?.merchantIds??[]})})}catch{n({shown:!1})}})(),!0):!1);async function Dt(){ct();let[e,t]=await Promise.all([te(`chromeExtensionAutofillKillswitch`),te(`chromeExtensionPhishingDetectionKillswitch`)]);e?S.debug(`Autofill disabled via browser extension config`):Oe(),t?S.debug(`Phishing detection disabled via browser extension config`):Le()}Dt();