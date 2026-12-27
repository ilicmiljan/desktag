import type { ReactNode } from 'react'
import styles from './ButtonLink.module.css'

type ButtonLinkProps = {
  href: string
  variant?: 'primary' | 'secondary'
  children: ReactNode
}

export function ButtonLink({ href, variant = 'primary', children }: ButtonLinkProps) {
  return (
    <a className={styles[variant]} href={href}>
      {children}
    </a>
  )
}
