import type { HttpContext } from '@adonisjs/core/http'
import Employee from '#models/employee' // মডেল ইমপোর্ট করতে ভুলবেন না


export default class EmployeesController {
  /**
   * Display a list of resource
   */
async index({ request, view }: HttpContext) {
  const search = request.input('search') || ''

  let query = Employee.query()

  if (search) {
    query.where((builder) => {
      builder
        .where('name', 'like', `%${search}%`)
        .orWhere('designation', 'like', `%${search}%`)
    })
  }

  const employees = await query

  return view.render('pages/employees/index', {
    employees,
    search,
  })
} /**
   * Display form to create a new record
   */
async create({ view }: HttpContext) {
  return view.render('pages/employees/create')
}
  /**
   * Handle form submission for the create action
   */
  async store({ request,response }: HttpContext) {

      await Employee.create({
    name: request.input('name'),
    joiningDate: request.input('joining_date'),
    designation: request.input('designation'),
    salary: request.input('salary'),
    email: request.input('email'),
    address: request.input('address'),
  })
     return response.redirect('/employees')
   }

  /**
   * Show individual record
   */
  async show({ params }: HttpContext) { }

  /**
   * Edit individual record
   */
async edit({ params, view }: HttpContext) {

  const employee = await Employee.findOrFail(params.id)

  return view.render('pages/employees/edit', {
    employee,
  })
}
  /**
   * Handle form submission for the edit action
   */
  async update({ params, request, response }: HttpContext) {
  const employee = await Employee.findOrFail(params.id)

  employee.name = request.input('name')
  employee.joiningDate = request.input('joining_date')
  employee.designation = request.input('designation')
  employee.salary = request.input('salary')
  employee.email = request.input('email')
  employee.address = request.input('address')

  await employee.save()

  return response.redirect('/employees')
}

  /**
   * Delete record
   */

  async destroy({ params, response }: HttpContext) {

  const employee = await Employee.findOrFail(params.id)

  await employee.delete()

  return response.redirect('/employees')
}
 }