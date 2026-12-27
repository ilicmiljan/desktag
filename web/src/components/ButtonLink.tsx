import type { ReactNode } from 'react'
import styles from './ButtonLink.module.css'

type ButtonLinkProps = {
  href: string
  variant?: 'primary' | 'secondary'
  target?: '_blank'
  children: ReactNode
}

export function ButtonLink({ href, variant = 'primary', target, children }: ButtonLinkProps) {
  return (
    <a className={styles[variant]} href={href} target={target}>
      {children}
    </a>
  )
}
